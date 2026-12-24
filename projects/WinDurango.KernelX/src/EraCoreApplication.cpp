#include "EraCoreApplication.h"

#ifdef WINRT_CROSS_PLATFORM
static WDCoreApplicationView* get_WDCoreApplicationView() 
{
    static ComPtr<WDCoreApplicationView> core_app_view = Make<WDCoreApplicationView>();
    return core_app_view.Get();
}
#endif

INT32 CoreApplicationEra::_abi_get_Id(HSTRING *value)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realCoreApplication->get_Id(value);
    #else
    return WindowsCreateString(L"WinDurangoGame", 14, value);
    #endif
}

INT32 CoreApplicationEra::_abi_add_Suspending(
    __FIEventHandler_1_Windows__CApplicationModel__CSuspendingEventArgs *handler, EventRegistrationToken *token)
{
    *token = EventRegistrationToken();
    return S_OK;
}

INT32 CoreApplicationEra::_abi_remove_Suspending(EventRegistrationToken token)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realCoreApplication->remove_Suspending(token);
    #else
    return S_OK;
    #endif
}

INT32 CoreApplicationEra::_abi_add_Resuming(__FIEventHandler_1_IInspectable *handler, EventRegistrationToken *token)
{
    *token = EventRegistrationToken();
    return S_OK;
}

INT32 CoreApplicationEra::_abi_remove_Resuming(EventRegistrationToken token)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realCoreApplication->remove_Resuming(token);
    #else
    return S_OK;
    #endif
}

/**
 * @todo Impl these using other hooks for wine
 */
INT32 CoreApplicationEra::_abi_get_Properties(ABI::Windows::Foundation::Collections::IPropertySet **value)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realCoreApplication->get_Properties(value);
    #else
    OutputDebugStringA("get_Properties Stubbed");
    *value = nullptr;
    return E_NOTIMPL;
    #endif
}

INT32 CoreApplicationEra::_abi_GetCurrentView(ABI::Windows::ApplicationModel::Core::ICoreApplicationView **value)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realCoreApplication->GetCurrentView(value);
    #else
    OutputDebugStringA("GetCurrentView");
    *value = get_WDCoreApplicationView();
    (*value)->AddRef();
    return S_OK;
    #endif
}

INT32 CoreApplicationEra::_abi_Run(ABI::Windows::ApplicationModel::Core::IFrameworkViewSource *viewSource)
{
    #ifndef WINRT_CROSS_PLATFORM
    FrameworkViewSourceEra *ViewSource = new FrameworkViewSourceEra(viewSource);
    return m_realCoreApplication->Run(ViewSource);
    #else
    OutputDebugStringA("Run");
    ComPtr<IFrameworkView> framework_view;
    HRESULT hr = viewSource->CreateView(&framework_view);
    
    if (FAILED(hr)) {
        OutputDebugStringA("Failed Run _1");
        return hr;
    }

    HRESULT hr_1 = framework_view->Initialize(get_WDCoreApplicationView());
    
    if (FAILED(hr_1)) {
        OutputDebugStringA("Failed Run _2");
        return hr_1;
    } else {
        OutputDebugStringA("Init Run _2");
    }
    return E_NOTIMPL;
    #endif
}

INT32 CoreApplicationEra::_abi_RunWithActivationFactories(
    ABI::Windows::Foundation::IGetActivationFactory *activationFactoryCallback)
{
    throw winrt::hresult_not_implemented();
}

HRESULT CoreApplicationEra::_abi_get_ResourceAvailability(ResourceAvailability *resourceAvailability)
{
    *resourceAvailability = ResourceAvailability_Full;
    return S_OK;
}

HRESULT CoreApplicationEra::_abi_add_ResourceAvailabilityChanged(
    winrt::Windows::Foundation::EventHandler<IInspectable> *handler, EventRegistrationToken *token)
{
    *token = EventRegistrationToken();
    return S_OK;
}

HRESULT CoreApplicationEra::_abi_remove_ResourceAvailabilityChanged(EventRegistrationToken token)
{
    return S_OK;
}

HRESULT CoreApplicationEra::get_DisableKinectGpuReservation(bool *Value)
{
    *Value = this->m_KinectGpuReservation;
    return S_OK;
}

HRESULT CoreApplicationEra::set_DisableKinectGpuReservation(bool Value)
{
    this->m_KinectGpuReservation = Value;
    return S_OK;
}

HRESULT CoreApplicationEra::get_MainView(ABI::Windows::ApplicationModel::Core::ICoreApplicationView **value)
{
    #ifndef WINRT_CROSS_PLATFORM
    OutputDebugStringA("MainView Stubbed");
    *value = nullptr;
    #else
    *value = get_WDCoreApplicationView();
    (*value)->AddRef();
    #endif
    return S_OK;
}

HRESULT CoreApplicationEra::Exit()
{
    return S_OK;
}

HRESULT CoreApplicationEra::add_Exiting(__FIEventHandler_1_IInspectable *handler, EventRegistrationToken *token)
{
    *token = EventRegistrationToken();
    return S_OK;
}

HRESULT CoreApplicationEra::remove_Exiting(EventRegistrationToken token)
{
    return S_OK;
}

HRESULT CoreApplicationEra::QueryInterface(const IID &riid, void **ppvObject)
{
    if (riid == __uuidof(IActivationFactory) || riid == __uuidof(IUnknown))
    {
        *ppvObject = static_cast<IActivationFactory *>(this);
        AddRef();
        return S_OK;
    }

    if (riid == __uuidof(ICoreApplicationEra))
    {
        *ppvObject = static_cast<ICoreApplicationEra *>(this);
        AddRef();
        return S_OK;
    }

    if (riid == __uuidof(ICoreApplicationResourceAvailabilityEra))
    {
        *ppvObject = static_cast<ICoreApplicationResourceAvailabilityEra *>(this);
        AddRef();
        return S_OK;
    }

    if (riid == __uuidof(ICoreApplicationGpuPolicyEra))
    {
        *ppvObject = static_cast<ICoreApplicationGpuPolicyEra *>(this);
        AddRef();
        return S_OK;
    }

    if (riid == __uuidof(ICoreImmersiveApplicationEra))
    {
        *ppvObject = static_cast<ICoreImmersiveApplicationEra *>(this);
        AddRef();
        return S_OK;
    }

    if (riid == __uuidof(ICoreApplicationExitEra))
    {
        *ppvObject = static_cast<ICoreApplicationExitEra *>(this);
        AddRef();
        return S_OK;
    }

    char iidstr[sizeof("{AAAAAAAA-BBBB-CCCC-DDEE-FFGGHHIIJJKK}")];
    OLECHAR iidwstr[sizeof(iidstr)];
    StringFromGUID2(riid, iidwstr, ARRAYSIZE(iidwstr));
    WideCharToMultiByte(CP_UTF8, 0, iidwstr, -1, iidstr, sizeof(iidstr), nullptr, nullptr);
    MessageBoxA(nullptr, iidstr, typeid(*this).name(), MB_OK);

    *ppvObject = nullptr;
    return E_NOINTERFACE;
}

ULONG CoreApplicationEra::AddRef()
{
    return InterlockedIncrement(&m_RefCount);
}

ULONG CoreApplicationEra::Release()
{
    ULONG RefCount = InterlockedDecrement(&m_RefCount);
    if (!RefCount) delete this;
    return RefCount;
}

HRESULT CoreApplicationEra::GetIids(ULONG *iidCount, IID **iids)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realFactory->GetIids(iidCount, iids);
    #else
    *iidCount = 0;
    *iids = nullptr;
    return S_OK;
    #endif
}

HRESULT CoreApplicationEra::GetRuntimeClassName(HSTRING *className)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realFactory->GetRuntimeClassName(className);
    #else
    *className = nullptr;
    return S_OK;
    #endif
}

HRESULT CoreApplicationEra::GetTrustLevel(TrustLevel *trustLevel)
{
    #ifndef WINRT_CROSS_PLATFORM
    return m_realFactory->GetTrustLevel(trustLevel);
    #else
    *trustLevel = BaseTrust;
    return S_OK;
    #endif
}

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDCoreApplicationView::get_CoreWindow(ABI::Windows::UI::Core::ICoreWindow** value) 
{
    OutputDebugStringA("CoreWindow Stubbed");
    *value = nullptr;
    return E_NOTIMPL;
}

HRESULT WDCoreApplicationView::add_Activated(__FITypedEventHandler_2_Windows__CApplicationModel__CCore__CCoreApplicationView_Windows__CApplicationModel__CActivation__CIActivatedEventArgs* handler, EventRegistrationToken* token)
{
    OutputDebugStringA("Activated Stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDCoreApplicationView::remove_Activated(EventRegistrationToken token)
{
    return S_OK;
}

HRESULT WDCoreApplicationView::get_IsMain(boolean* value)
{
    *value = true;
    return S_OK;
}

HRESULT WDCoreApplicationView::get_IsHosted(boolean* value)
{
    *value = false;
    return S_OK;
}
#endif