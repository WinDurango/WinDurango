#include "WDJsonObject.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDPackageId::get_Name(HSTRING* value) 
{
    OutputDebugStringA("get_Name");

    if (!value)
    {
        return E_POINTER;
    }

    std::wstring name = pugi::as_wide(m_identity.attribute("Name").as_string("WinDurangoGame"));
    return WindowsCreateString(name.c_str(), static_cast<UINT32>(name.size()), value);
}

HRESULT WDPackageId::get_Version(PackageVersion* value) 
{
    OutputDebugStringA("get_Version");

    if (!value)
    {
        return E_POINTER;
    }

    PackageVersion result {};

    std::istringstream stream { m_identity.attribute("Version").as_string("1.0.0.0") };
    char dot;

    stream >> result.Major >> dot >> result.Minor >> dot
        >> result.Build >> dot >> result.Revision;
    
    *value = result;

    return S_OK;
}

HRESULT WDPackageId::get_Architecture(ProcessorArchitecture* value) 
{
    OutputDebugStringA("get_Architecture stubbed");
    if (!value)
    {
        return E_POINTER;
    }

    std::string arch = m_identity.attribute("ProcessorArchitecture").as_string("x64");

    if (arch == "x64")
    {
        *value = ProcessorArchitecture_X64;
    } else if (arch == "x86")
    {
        *value = ProcessorArchitecture_X86;
    } else if (arch == "neutral")
    {
        *value = ProcessorArchitecture_Neutral;
    } else 
    {
        *value = ProcessorArchitecture_Unknown;
    }

    return S_OK;
}

HRESULT WDPackageId::get_ResourceId(HSTRING* value) 
{
    OutputDebugStringA("get_ResourceId");

    if (!value)
    {
        return E_POINTER;
    }

    std::wstring resource_id = pugi::as_wide(m_identity.attribute("ResourceId").as_string(""));
    return WindowsCreateString(resource_id.c_str(), static_cast<UINT32>(resource_id.size()), value);
}

HRESULT WDPackageId::get_Publisher(HSTRING* value) 
{
    OutputDebugStringA("get_Publisher");

    if (!value)
    {
        return E_POINTER;
    }

    std::wstring publisher = pugi::as_wide(m_identity.attribute("Publisher").as_string("CN=WinDurangoTeam"));
    return WindowsCreateString(publisher.c_str(), static_cast<UINT32>(publisher.size()), value);
}

HRESULT WDPackageId::get_PublisherId(HSTRING* value) 
{
    OutputDebugStringA("get_PublisherId");
    if (!value)
    {
        return E_POINTER;
    }

    std::string publisher_id = getPublisherHash(m_identity.attribute("Publisher").as_string("CN=WinDurangoTeam"));
    std::wstring w_publisher_id { winrt::to_hstring(publisher_id) };
    return WindowsCreateString(w_publisher_id.c_str(), static_cast<UINT32>(w_publisher_id.size()), value);
}

HRESULT WDPackageId::get_FullName(HSTRING* value) 
{
    OutputDebugStringA("get_FullName");
    if (!value)
    {
        return E_POINTER;
    }

    std::string name = m_identity.attribute("Name").as_string("WinDurangoGame");
    std::string version = m_identity.attribute("Version").as_string("1.0.0.0");
    std::string arch = m_identity.attribute("ProcessorArchitecture").as_string("x64");
    std::string resource_id = m_identity.attribute("ResourceId").as_string("");
    std::string publisher_id = getPublisherHash(m_identity.attribute("Publisher").as_string("CN=WinDurangoTeam"));

    /**
     * @note Fun Fact: The reason those id's have a double `_` is bc the resource_id is empty. - CT5
     */
    std::string full_name = name + "_" + version + "_" + arch + "_" + resource_id + "_" + publisher_id;
    std::wstring w_full_name { winrt::to_hstring(full_name) };
    return WindowsCreateString(w_full_name.c_str(), static_cast<UINT32>(w_full_name.size()), value);
}

HRESULT WDPackageId::get_FamilyName(HSTRING* value) 
{
    OutputDebugStringA("get_FamilyName");
    if (!value)
    {
        return E_POINTER;
    }

    std::string name = m_identity.attribute("Name").as_string("WinDurangoGame");
    std::string publisher_id = getPublisherHash(m_identity.attribute("Publisher").as_string("CN=WinDurangoTeam"));

    /**
     * @note Fun Fact: The reason those id's have a double `_` is bc the resource_id is empty. - CT5
     */
    std::string family_name = name + "_" + publisher_id;
    std::wstring w_family_name { winrt::to_hstring(family_name) };
    return WindowsCreateString(w_family_name.c_str(), static_cast<UINT32>(w_family_name.size()), value);
}

HRESULT WDPackageId::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.ApplicationModel.PackageId", 34, className);
}

HRESULT WDPackageId::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

std::string WDPackageId::getPublisherHash(std::string publisher) {
    const char b_alpha[33] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";

    uint8_t hash[32];

    std::wstring w_pub(publisher.begin(), publisher.end());

    SHA256((uint8_t*)w_pub.c_str(), w_pub.size() * sizeof(wchar_t), hash);

    std::string bits;
    for (int i = 0; i < 8; i++) {
        for (int b = 7; b >= 0; b--) {
            bits.push_back(((hash[i] >> b) & 1) ? '1' : '0');
        }
    }
    bits.push_back('0');

    std::string result;
    result.reserve(13);
    for (int i = 0; i < 65; i += 5) {
        int idx = 0;
        for (int b = 0; b < 5; b++) {
            idx = (idx << 1) | (bits[i + b] - '0');
        }
        result += (char)tolower(b_alpha[idx]);
    }

    return result;
}

WDPackage::WDPackage()
{
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);

    std::filesystem::path exe_dir = std::filesystem::path(path).parent_path();

    m_app_dir = winDurango->rootDir->openFolder(exe_dir);

    if (!m_app_dir)
    {
        OutputDebugStringA("Failed to init WDPackage");
        return;
    }

    if (!m_appx_manifest.load_file((exe_dir / L"AppxManifest.xml").c_str()))
    {
        OutputDebugStringA("Failed to open Appx Manifest - WDPackage");
        return;
    }

    m_init = true;
}

HRESULT WDPackage::ActivateInstance(IInspectable** instance)
{
    OutputDebugStringA("ActivateInstance stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::get_Current(IPackage** value) 
{
    OutputDebugStringA("get_Current");

    if (!value)
    {
        return E_POINTER;
    }

    *value = this;
    AddRef();

    return S_OK;
}

HRESULT WDPackage::get_Id(IPackageId** value) 
{
    OutputDebugStringA("get_Id");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    return Make<WDPackageId>(m_appx_manifest.child("Package").child("Identity")).CopyTo(value);
}

HRESULT WDPackage::get_InstalledLocation(IStorageFolder** value) 
{
    OutputDebugStringA("get_InstalledLocation stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::get_IsFramework(boolean* value) 
{
    OutputDebugStringA("get_IsFramework");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    *value = false;
    return S_OK;
}

HRESULT WDPackage::get_Dependencies(__FIVectorView_1_Windows__CApplicationModel__CPackage** value) 
{
    OutputDebugStringA("get_Dependencies");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    try 
    {
        auto view = winrt::single_threaded_vector<winrt::Windows::ApplicationModel::Package>().GetView();

        *value = reinterpret_cast<__FIVectorView_1_Windows__CApplicationModel__CPackage*>(winrt::detach_abi(view));
    } catch (...)
    {
        return winrt::to_hresult();
    }

    return S_OK;
}

HRESULT WDPackage::get_DisplayName(HSTRING* value) 
{
    OutputDebugStringA("get_DisplayName");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    std::string display_name = m_appx_manifest.child("Package")
        .child("Properties")
        .child("DisplayName")
        .text().as_string();
    std::wstring w_display_name = pugi::as_wide(display_name);
    return WindowsCreateString(w_display_name.c_str(), static_cast<UINT32>(w_display_name.size()), value);
}

HRESULT WDPackage::get_PublisherDisplayName(HSTRING* value) 
{
    OutputDebugStringA("get_PublisherDisplayName");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    std::string publisher_display_name = m_appx_manifest.child("Package")
        .child("Properties")
        .child("PublisherDisplayName")
        .text().as_string();
    std::wstring w_publisher_display_name = pugi::as_wide(publisher_display_name);
    return WindowsCreateString(w_publisher_display_name.c_str(), static_cast<UINT32>(w_publisher_display_name.size()), value);
}

HRESULT WDPackage::get_Description(HSTRING* value) 
{
    OutputDebugStringA("get_Description");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    std::string description = m_appx_manifest.child("Package")
        .child("Properties")
        .child("Description")
        .text().as_string();
    std::wstring w_description = pugi::as_wide(description);
    return WindowsCreateString(w_description.c_str(), static_cast<UINT32>(w_description.size()), value);
}

HRESULT WDPackage::get_Logo(IUriRuntimeClass** value) 
{
    OutputDebugStringA("get_Logo");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    std::string logo = m_appx_manifest.child("Package")
        .child("Properties")
        .child("Logo")
        .text().as_string();
    
    std::filesystem::path logo_path = m_app_dir->path() / pugi::as_wide(logo);

    try {
        winrt::Windows::Foundation::Uri uri{ L"file:///" + logo_path.generic_wstring() };

        *value = reinterpret_cast<IUriRuntimeClass*>(winrt::detach_abi(uri));
    } catch (...)
    {
        return winrt::to_hresult();
    }

    return S_OK;
}

HRESULT WDPackage::get_IsResourcePackage(boolean* value) 
{
    OutputDebugStringA("get_IsResourcePackage");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    *value = false;

    return S_OK;
}

HRESULT WDPackage::get_IsBundle(boolean* value) 
{
    OutputDebugStringA("get_IsBundle");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    *value = false;

    return S_OK;
}

HRESULT WDPackage::get_IsDevelopmentMode(boolean* value) 
{
    OutputDebugStringA("get_IsDevelopmentMode");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    *value = false;

    return S_OK;
}

HRESULT WDPackage::get_Status(IPackageStatus** value) 
{
    OutputDebugStringA("get_Status stubbed");

    return E_NOIMPL;
}

HRESULT WDPackage::get_InstalledDate(DateTime* value) 
{
    OutputDebugStringA("get_InstalledDate stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::GetAppListEntriesAsync(__FIAsyncOperation_1___FIVectorView_1_Windows__CApplicationModel__CCore__CAppListEntry** value) 
{
    OutputDebugStringA("GetAppListEntriesAsync stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::get_InstallDate(DateTime* value) 
{
    OutputDebugStringA("get_InstallDate stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::GetThumbnailToken(HSTRING* value) 
{
    OutputDebugStringA("GetThumbnailToken stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::Launch(HSTRING value) 
{
    OutputDebugStringA("Launch stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::get_SignatureKind(PackageSignatureKind* value) 
{
    OutputDebugStringA("get_SignatureKind stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::get_IsOptional(boolean* value) 
{
    OutputDebugStringA("get_IsOptional");

    if (!m_init)
    {
        return E_NOIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    *value = false;

    return S_OK;
}

HRESULT WDPackage::VerifyContentIntegrityAsync(__FIAsyncOperation_1_boolean** value) 
{
    OutputDebugStringA("VerifyContentIntegrityAsync stubbed");
    return E_NOIMPL;
}

HRESULT WDPackage::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.ApplicationModel.Package", 32, className);
}

HRESULT WDPackage::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}
#endif