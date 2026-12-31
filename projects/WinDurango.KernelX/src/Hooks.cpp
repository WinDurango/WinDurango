#pragma comment(lib, "runtimeobject.lib")
#include "Hooks.h"
#include "kernelx.h"
#include "Logan.h"
#include "CurrentApp.h"
#include "WDDataWriter.h"
#include "WDDataReader.h"
#include "WDJsonArray.h"
#include "WDPackage.h"
#include "WDRatedContentRestrictions.h"
#include "WDBuffer.h"
#include <detours/detours.h>
#include <wrl.h>
#include <windows.h>
#include "MMDeviceEnumerator.h"

using namespace ABI::Windows::ApplicationModel::Store;

std::shared_ptr<wd::common::WinDurango> winDurango;

HRESULT WINAPI WdRoGetActivationFactory(_In_ HSTRING activatableClassId, _In_ REFIID iid, _COM_Outptr_ void **factory);

HRESULT WINAPI WdRoGetActivationFactoryCore(_In_ HSTRING activatableClassId, _In_ REFIID iid, _COM_Outptr_ void **factory);

static PFNROGETACTIVATIONFACTORY g_RoGetActivationFactory = RoGetActivationFactory;

static std::vector<PFNGETACTIVATIONFACTORY> g_RoEntryPoints;

BOOL WDCheckTokenCapability(HANDLE TokenHandle, PSID CapabilitySidToCheck, PBOOL HasCapability)
{
    OutputDebugStringA("WDCheckTokenCapability stubbed");

    if (HasCapability == NULL) 
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }

    *HasCapability = TRUE;
    return TRUE;
}

HRESULT WDRoCaptureErrorContext(HRESULT hr)
{
    winDurango->log.Log("WinDurango::KernelX", "WDRoCaptureErrorContext 0x{:08X}", static_cast<uint32_t>(hr));
    return S_OK;
}

HRESULT XWineGetImport(_In_opt_ HMODULE Module, _In_ HMODULE ImportModule, _In_ LPCSTR Import,
                       _Out_ PIMAGE_THUNK_DATA *pThunk)
{
importProcedure:
    if (ImportModule == nullptr)
        return E_INVALIDARG;

    if (pThunk == nullptr)
        return E_POINTER;

    if (Module == nullptr)
        Module = GetModuleHandleW(nullptr);

    auto dosHeader = (PIMAGE_DOS_HEADER)Module;
    auto ntHeaders = (PIMAGE_NT_HEADERS)((PBYTE)Module + dosHeader->e_lfanew);
    auto directory = &ntHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];

    if (directory->VirtualAddress == 0)
        return E_FAIL;

    auto peImports = (PIMAGE_IMPORT_DESCRIPTOR)((PBYTE)Module + directory->VirtualAddress);

    for (size_t i = 0; peImports[i].Name; i++)
    {
        if (GetModuleHandleA((LPCSTR)((PBYTE)Module + peImports[i].Name)) != ImportModule)
            continue;

        auto iatThunks = (PIMAGE_THUNK_DATA)((PBYTE)Module + peImports[i].FirstThunk);
        auto intThunks = (PIMAGE_THUNK_DATA)((PBYTE)Module + peImports[i].OriginalFirstThunk);

        for (size_t j = 0; intThunks[j].u1.AddressOfData; j++)
        {
            if ((intThunks[j].u1.AddressOfData & IMAGE_ORDINAL_FLAG) != 0)
            {
                if (!IS_INTRESOURCE(Import))
                    continue;

                if (((intThunks[j].u1.Ordinal & ~IMAGE_ORDINAL_FLAG) == (ULONG_PTR)Import))
                {
                    *pThunk = &iatThunks[j];
                    return S_OK;
                }

                continue;
            }

            if (strcmp(((PIMAGE_IMPORT_BY_NAME)((PBYTE)Module + intThunks[j].u1.AddressOfData))->Name, Import))
                continue;

            *pThunk = &iatThunks[j];
            return S_OK;
        }
    }

    //Rodrigo Todescatto: I did this masterpiece. It looks awful, yet works perfectly. Never mess with something if it works.
    if (ImportModule == GetModuleHandleW(L"vccorlib110.dll"))
    {
        ImportModule = GetModuleHandleW(L"vccorlib120.dll");
        if (ImportModule)
        {
            goto importProcedure;
        }
        else
        {
            ImportModule = GetModuleHandleW(L"vccorlib140.dll");
            if (ImportModule)
            {
                goto importProcedure;
            }
        }
    }

    *pThunk = nullptr;
    return E_FAIL;
}

HRESULT XWinePatchImport(_In_opt_ HMODULE Module, _In_ HMODULE ImportModule, _In_ PCSTR Import, _In_ PVOID Function)
{
    DWORD protect;
    PIMAGE_THUNK_DATA pThunk;
    HRESULT hr = XWineGetImport(Module, ImportModule, Import, &pThunk);
    if (FAILED(hr))
        return hr;

    if (!VirtualProtect(&pThunk->u1.Function, sizeof(ULONG_PTR), PAGE_READWRITE, &protect))
        return GetLastError();

    pThunk->u1.Function = (ULONG_PTR)Function;

    if (!VirtualProtect(&pThunk->u1.Function, sizeof(ULONG_PTR), protect, &protect))
        return GetLastError();

    return S_OK;
}

HRESULT PatchNeededImports(_In_opt_ HMODULE Module, _In_ HMODULE ImportModule, _In_ PCSTR Import, _In_ PVOID Function)
{
    PIMAGE_THUNK_DATA pThunk;
    HRESULT hr = XWineGetImport(Module, ImportModule, Import, &pThunk);
    if (FAILED(hr))
        return hr;

    return XWinePatchImport(Module, ImportModule, Import, Function);
}

HMODULE GetRuntimeModule()
{
    std::array<const wchar_t *, 3> modules = {L"vccorlib110.dll", L"vccorlib120.dll", L"vccorlib140.dll"};
    HMODULE hModule = nullptr;

    for (auto &module : modules)
    {
        HMODULE Module = GetModuleHandleW(module);
        if (Module != nullptr)
        {
            hModule = Module;
            break;
        }
    }

    return hModule;
}

template <typename T> inline T GetVTableMethod(void *table_base, std::uintptr_t index)
{
    return (T)((*reinterpret_cast<std::uintptr_t **>(table_base))[index]);
}

HRESULT __stdcall EraAppActivateInstance(IActivationFactory *thisptr, IInspectable **instance)
{
    IInspectable *pInstance = nullptr;
    HRESULT hr = TrueActivateInstance(thisptr, &pInstance);
    if (FAILED(hr))
        return hr;

    *instance = new EraLicenseInformationWrapper(reinterpret_cast<ILicenseInformation*>(pInstance));
    return S_OK;
}

HRESULT __stdcall EraGetForCurrentThread(ICoreWindowStatic *pThis, CoreWindow **ppWindow)
{
    HRESULT hr = TrueGetForCurrentThread(pThis, ppWindow);
    if (FAILED(hr))
    {
        return hr;
    }

    if (*ppWindow == NULL)
    {
        return hr;
    }

    if (IsXboxCallee())
    {
        *reinterpret_cast<ICoreWindowEra **>(ppWindow) = new CoreWindowEra(*ppWindow);
    }

    return hr;
}

HRESULT __stdcall EraGetForCurrentView(ABI::Windows::Devices::Input::IMouseDeviceStatics *statics,
                                       ABI::Windows::Devices::Input::IMouseDevice **mouseDevice)
{
    HRESULT hr = TrueGetForCurrentView(statics, mouseDevice);
    if (FAILED(hr))
    {
        return hr;
    }

    if (*mouseDevice == NULL)
    {
        return hr;
    }

    if (IsXboxCallee())
    {
        *reinterpret_cast<IMouseDeviceEra**>(mouseDevice) = new MouseDeviceEra(*mouseDevice);
    }

    return hr;
}

HWND __stdcall EraCreateWindowInBandEx(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int x,
                                       int y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
                                       HINSTANCE hInstance, LPVOID lpParam, DWORD dwBand, DWORD dwTypeFlags)
{
    if (dwExStyle & WS_EX_NOREDIRECTIONBITMAP)
    {
        dwExStyle &= ~WS_EX_NOREDIRECTIONBITMAP;
    }

    return TrueCreateWindowInBandEx(dwExStyle, lpClassName, lpWindowName, dwStyle, x, y, nWidth, nHeight, hWndParent,
                                    hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
}

HRESULT __stdcall EraCoCreateInstance(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid,
                                      LPVOID *ppv)
{
    HRESULT hr = TrueCoCreateInstance(rclsid, pUnkOuter, dwClsContext, riid, ppv);
    if (FAILED(hr))
        return hr;

    if (riid == __uuidof(IMMDeviceEnumerator))
    {
        *ppv = new MMDeviceEnumeratorWrapper(static_cast<IMMDeviceEnumerator*>(*ppv));
        return S_OK;
    }

    return hr;
}

static void WdRoInitializeLibraries()
{
    static std::vector<std::wstring> s_RoLibraryNames = {
        L"Microsoft.Xbox.GameChat.dll",
        L"Microsoft.Xbox.Services.dll",
        L"Microsoft.XBox.Services.dll",
        L"SystemUI.Api.dll",
        L"XboxUI.Api.dll",
    };

    #ifdef WINRT_CROSS_PLATFORM
    HMODULE kinect_dll = LoadLibraryW(L"KinectService.exe");
    XWinePatchImport(kinect_dll, GetModuleHandleW(L"KERNEL32.dll"), "CheckTokenCapability", WDCheckTokenCapability);
    #endif

    for (auto name : s_RoLibraryNames)
    {
        HMODULE dll = LoadLibraryW(name.c_str());
        if (dll != nullptr)
        {
            #ifdef WINRT_CROSS_PLATFORM
            XWinePatchImport(dll, GetModuleHandleW(L"combase.dll"), "CoGetObjectContext", WDCoGetObjectContext);
            #endif
            if (auto pfn = GetProcAddress(dll, "DllGetActivationFactory"); pfn != nullptr)
            {
                g_RoEntryPoints.push_back(reinterpret_cast<PFNGETACTIVATIONFACTORY>(pfn));

                XWinePatchImport(dll, GetRuntimeModule(), "?GetActivationFactoryByPCWSTR@@YAJPEAXAEAVGuid@Platform@@PEAPEAX@Z", GetActivationFactoryRedirect);
            }
        }
    }
    if (auto dll = LoadLibraryW(L"winrt_x.dll"); dll != nullptr)
    {
        #ifdef WINRT_CROSS_PLATFORM
        XWinePatchImport(dll, GetModuleHandleW(L"api-ms-win-core-com-l1-1-0.dll"), "CoGetObjectContext", WDCoGetObjectContext);
        #endif
        if (auto pfn = GetProcAddress(dll, "GetActivationFactory"); pfn != nullptr)
        {
            g_RoEntryPoints.push_back(reinterpret_cast<PFNGETACTIVATIONFACTORY>(pfn));

            XWinePatchImport(dll, GetRuntimeModule(), "?GetActivationFactoryByPCWSTR@@YAJPEAXAEAVGuid@Platform@@PEAPEAX@Z", GetActivationFactoryRedirect);
        }
    }
    if (auto dll = LoadLibraryW(L"windows.kinect.dll"); dll != nullptr)
    {
        if (auto pfn = GetProcAddress(dll, "GetActivationFactory"); pfn != nullptr)
        {
            g_RoEntryPoints.push_back(reinterpret_cast<PFNGETACTIVATIONFACTORY>(pfn));

            XWinePatchImport(dll, GetRuntimeModule(), "?GetActivationFactoryByPCWSTR@@YAJPEAXAEAVGuid@Platform@@PEAPEAX@Z", GetActivationFactoryRedirect);
        }
    }
    #ifdef WINRT_CROSS_PLATFORM
    /**
     * @note for Sonic Mania
     */
    if (auto dll = LoadLibraryW(L"d3d11_x.dll"); dll != nullptr)
    {
        XWinePatchImport(dll, GetModuleHandleW(L"combase.dll"), "RoGetActivationFactory", WdRoGetActivationFactory);
    }

    static std::vector<std::wstring> rocapture_RoLibraryNames = {
        L"",
        L"Microsoft.Xbox.Services.dll",
        L"Microsoft.Xbox.GameChat.dll",
        L"winrt_x.dll",
        L"vccorlib110.dll",
        L"vccorlib140.dll",
        L"msvcp140.dll",
        L"concrt140.dll"
    };
    
    if (auto dll = GetModuleHandleW(L"combase.dll"); dll != nullptr)
    {
        for (auto name : rocapture_RoLibraryNames)
        {
            HMODULE f_dll = GetModuleHandleW(name.empty() ? nullptr : name.c_str());
            if (f_dll)
            {
                XWinePatchImport(f_dll, dll, "RoCaptureErrorContext", WDRoCaptureErrorContext);
                OutputDebugStringA("patched1");
            }
        }
    }

    static std::vector<std::wstring> acphal_RoLibraryNames = {
        L"kernelx.dll",
        L"kernel32.dll",
        L"api-ms-win-core-file-l1-1-0.dll",
        L"api-ms-win-core-file-l1-2-0.dll",
        L"api-ms-win-core-io-l1-1-0.dll",
        L"api-ms-win-core-io-l1-1-1.dll",
    };
    
    if (auto dll = LoadLibraryW(L"AcpHal.dll"); dll != nullptr)
    {
        for (auto name : acphal_RoLibraryNames)
        {
            HMODULE f_dll = GetModuleHandleW(name.c_str());
            if (f_dll)
            {
                XWinePatchImport(dll, f_dll, "CreateFileW", EraCreateFileW);
                XWinePatchImport(dll, f_dll, "DeviceIoControl", EraDeviceIoControl);
                OutputDebugStringA("patched");
            }
        }
    }
    #endif
}

static void WdRoInitializeClasses()
{

}

static BOOL WdRoInitialize(
    _Inout_ PINIT_ONCE InitOnce,
    _Inout_opt_ PVOID Parameter,
    _Out_opt_ PVOID *Context)
{
    WdRoInitializeLibraries();
    WdRoInitializeClasses();
    return TRUE;
}

static void WdRoEnsureInitialized()
{
    static volatile bool s_Initialized;
    static INIT_ONCE s_InitOnce = INIT_ONCE_STATIC_INIT;
    InitOnceExecuteOnce(&s_InitOnce, WdRoInitialize, nullptr, nullptr);
}

_Use_decl_annotations_
HRESULT WINAPI WdRoGetActivationFactoryCore(
    HSTRING activatableClassId,
    REFIID iid,
    void **factory)
{
    const wchar_t *rawString = WindowsGetStringRawBuffer(activatableClassId, nullptr);

    std::wstring rsws(rawString);
    std::string rss(rsws.begin(), rsws.end());

    if (rss == std::string("Windows.ApplicationModel.Core.CoreApplication"))
    {
        #ifndef WINRT_CROSS_PLATFORM
        ComPtr<IActivationFactory> realFactory;

        HRESULT hr = RoGetActivationFactory(Microsoft::WRL::Wrappers::HStringReference::HStringReference(
                                                RuntimeClass_Windows_ApplicationModel_Core_CoreApplication)
                                                .Get(),
                                            IID_PPV_ARGS(&realFactory));

        if (FAILED(hr))
            return hr;

        ComPtr<CoreApplicationEra> wrappedFactory = Make<CoreApplicationEra>(realFactory);

        return wrappedFactory.CopyTo(iid, factory);
        #else
        Microsoft::WRL::ComPtr<CoreApplicationEra> app = Microsoft::WRL::Make<CoreApplicationEra>();
        return app.CopyTo(iid, factory);
        #endif
    }

    if (rss == std::string("Windows.Storage.ApplicationData"))
    {
        ComPtr<IActivationFactory> realFactory;

        HRESULT hr = RoGetActivationFactory(Microsoft::WRL::Wrappers::HStringReference::HStringReference(
                                                RuntimeClass_Windows_Storage_ApplicationData)
                                                .Get(),
                                            IID_PPV_ARGS(&realFactory));

        if (FAILED(hr))
            return hr;

        ComPtr<ApplicationDataEra> wrappedFactory = Make<ApplicationDataEra>(realFactory);

        return wrappedFactory.CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.ApplicationModel.Package"))
    {
        ComPtr<IActivationFactory> realFactory;

        #ifndef WINRT_CROSS_PLATFORM
        HRESULT hr = RoGetActivationFactory(Microsoft::WRL::Wrappers::HStringReference::HStringReference(
                                                RuntimeClass_Windows_ApplicationModel_Package)
                                                .Get(),
                                            IID_PPV_ARGS(&realFactory));

        if (FAILED(hr))
            return hr;
        #else
        ComPtr<WDPackage> wd_package = WDPackage::GetInstance();
        if (!wd_package)
        {
            return E_OUTOFMEMORY;
        }

        HRESULT hr = wd_package.As(&realFactory);
        if (FAILED(hr))
            return hr;
        #endif

        ComPtr<PackageEra> wrappedFactory = Make<PackageEra>(realFactory);

        return wrappedFactory.CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.Networking.Connectivity.NetworkInformation"))
    {
        ComPtr<IActivationFactory> realFactory;

        HRESULT hr = RoGetActivationFactory(Microsoft::WRL::Wrappers::HStringReference::HStringReference(
                                                RuntimeClass_Windows_Networking_Connectivity_NetworkInformation)
                                                .Get(),
                                            IID_PPV_ARGS(&realFactory));

        if (FAILED(hr))
            return hr;

        ComPtr<NetworkInformationEra> wrappedFactory = Make<NetworkInformationEra>(realFactory);

        return wrappedFactory.CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.UI.Core.CoreWindow"))
    {
        #ifndef WINRT_CROSS_PLATFORM
        ComPtr<ICoreWindowStatic> coreWindowStatic;
        HRESULT hr = RoGetActivationFactory(
            Microsoft::WRL::Wrappers::HStringReference::HStringReference(RuntimeClass_Windows_UI_Core_CoreWindow).Get(),
            IID_PPV_ARGS(&coreWindowStatic));
        if (FAILED(hr))
        {
            DebugBreak();
            return hr;
        }

        if (!TrueGetForCurrentThread)
        {
            *reinterpret_cast<void **>(&TrueGetForCurrentThread) = (*reinterpret_cast<void ***>(coreWindowStatic.Get()))[6];

            DetourTransactionBegin();
            DetourUpdateThread(GetCurrentThread());
            DetourAttach(reinterpret_cast<PVOID*>(&TrueGetForCurrentThread), EraGetForCurrentThread);
            DetourTransactionCommit();
        }

        return coreWindowStatic.CopyTo(iid, factory);
        #else
        return Microsoft::WRL::Make<WDCoreWindowStatics>().CopyTo(iid, factory);
        #endif
    }

    if (rss == std::string("Windows.ApplicationModel.Store.CurrentApp"))
    {
        #ifndef WINRT_CROSS_PLATFORM
        HRESULT hr = g_RoGetActivationFactory(activatableClassId, iid, factory);

        if (FAILED(hr))
            return hr;

        if (!TrueActivateInstance) {
            TrueActivateInstance = GetVTableMethod<decltype(TrueActivateInstance)>(*factory, 6);

            DetourTransactionBegin();
            DetourUpdateThread(GetCurrentThread());
            DetourAttach(reinterpret_cast<PVOID*>(&TrueActivateInstance), EraAppActivateInstance);
            DetourTransactionCommit();
        }
        #else
        EraCurrentAppWrapper* app = new EraCurrentAppWrapper(nullptr);

        HRESULT hr = app->QueryInterface(iid, factory);
        app->Release();

        return hr;
        #endif
    }

    if (rss == std::string("Windows.Devices.Input.MouseDevice"))
    {
        ComPtr<ABI::Windows::Devices::Input::IMouseDeviceStatics> mouseDeviceStatic;
        HRESULT hr = RoGetActivationFactory(Microsoft::WRL::Wrappers::HStringReference::HStringReference(RuntimeClass_Windows_Devices_Input_MouseDevice).Get(), IID_PPV_ARGS(&mouseDeviceStatic));
        if (FAILED(hr))
        {
            DebugBreak();
            return hr;
        }

        if (!TrueGetForCurrentView)
        {
            *reinterpret_cast<void **>(&TrueGetForCurrentView) = (*reinterpret_cast<void ***>(mouseDeviceStatic.Get()))[6];

            DetourTransactionBegin();
            DetourUpdateThread(GetCurrentThread());
            DetourAttach(reinterpret_cast<PVOID*>(&TrueGetForCurrentView), EraGetForCurrentView);
            DetourTransactionCommit();
        }

        return mouseDeviceStatic.CopyTo<ABI::Windows::Devices::Input::IMouseDeviceStatics>((ABI::Windows::Devices::Input::IMouseDeviceStatics**)factory);
    }

    if (rss == std::string("Windows.UI.Input.GestureRecognizer"))
    {
        ComPtr<IInspectable> Instance;
        HRESULT hr = g_RoGetActivationFactory(Microsoft::WRL::Wrappers::HStringReference(RuntimeClass_Windows_UI_Input_GestureRecognizer).Get(), IID_PPV_ARGS(&Instance)); 
        if (FAILED(hr))
            return hr;

        ComPtr<ABI::Windows::UI::Input::IGestureRecognizer> GestureRecognizer;
        hr = Instance->QueryInterface(iid, reinterpret_cast<void**>(GestureRecognizer.GetAddressOf()));
        if (FAILED(hr))
            return hr;

        *factory = new GestureRecognizerEra(GestureRecognizer.Detach());
        return S_OK;
    }

    #ifdef WINRT_CROSS_PLATFORM
    if (rss == std::string("Windows.Data.Json.JsonObject"))
    {
        return Microsoft::WRL::Make<WDJsonObjectStatics>().CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.Data.Json.JsonArray"))
    {
        return Microsoft::WRL::Make<WDJsonArrayStatics>().CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.Storage.Streams.DataWriter"))
    {
        return Microsoft::WRL::Make<WDDataWriterStatics>().CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.Storage.Streams.DataReader"))
    {
        return Microsoft::WRL::Make<WDDataReaderStatics>().CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.Media.ContentRestrictions.RatedContentRestrictions"))
    {
        return Microsoft::WRL::Make<WDRatedContentRestrictionsStatics>().CopyTo(iid, factory);
    }

    if (rss == std::string("Windows.Storage.Streams.Buffer"))
    {
        return Microsoft::WRL::Make<WDBufferStatics>().CopyTo(iid, factory);
    }
    #endif

    for (auto pfn : g_RoEntryPoints)
    {
        ComPtr<IActivationFactory> temp;
        if (SUCCEEDED(pfn(activatableClassId, temp.GetAddressOf())))
        {
            HRESULT hr = temp.CopyTo(iid, factory);
            return hr;
        }
    }

    return g_RoGetActivationFactory(activatableClassId, iid, factory);
}

_Use_decl_annotations_
HRESULT WINAPI WdRoGetActivationFactory(
    HSTRING activatableClassId,
    REFIID iid,
    void **factory)
{
    winDurango = wd::common::WinDurango::GetInstance();
    if (!winDurango->inited())
    {
#ifdef WINRT_CROSS_PLATFORM
        std::shared_ptr<wd::common::interfaces::storage::Directory> rootDir =
            std::make_shared<wd::impl::native::interfaces::storage::NativeDirectory>("");
        winDurango->Init(rootDir);
#else
        std::shared_ptr<wd::common::interfaces::storage::Directory> rootDir =
            std::make_shared<wd::impl::winrt::interfaces::storage::WinRTDirectory>("");
        winDurango->Init(rootDir);
#endif
    }
    WdRoEnsureInitialized();
    return WdRoGetActivationFactoryCore(activatableClassId, iid, factory);
}

HRESULT WINAPI GetActivationFactoryRedirect(PCWSTR str, REFIID riid, void **ppFactory)
{
    HRESULT hr = WdRoGetActivationFactory(HStringReference{str}.Get(), riid, ppFactory);

    if (FAILED(hr))
    {
        const wchar_t *rawString = WindowsGetStringRawBuffer(HStringReference{str}.Get(), nullptr);
        std::wstring rsws(rawString);
        std::string rss(rsws.begin(), rsws.end());
        winDurango->log.Log("WinDurango::KernelX", "EraRoGetActivationFactory: {}", rss); 
    }

    return hr;
}