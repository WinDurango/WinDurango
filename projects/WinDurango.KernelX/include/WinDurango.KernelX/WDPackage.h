#pragma once
#include <windows.foundation.h>
#include <windows.data.json.h>
#include <windows.system.h>
#include <windows.ui.core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <windows.h>
#include <wrl.h>
#include <CoreWindow.h>
#include <windows.applicationmodel.h>
#include <windows.storage.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.ApplicationModel.h>
#include <nlohmann/json.hpp>
#include <pugixml.hpp>
#include <openssl/sha.h>
#include "kernelx.h"

using namespace Microsoft::WRL;
using namespace ABI::Windows::Foundation;
using namespace ABI::Windows::UI::Core;
using namespace ABI::Windows::System;
using namespace ABI::Windows::Data::Json;
using namespace ABI::Windows::ApplicationModel;
using namespace ABI::Windows::Storage;

#ifdef WINRT_CROSS_PLATFORM
/**
 * @note docs
 * https://github.com/wmliang/wdk-10/blob/master/Include/10.0.10586.0/winrt/Windows.ApplicationModel.h
 */
class WDPackageId : public RuntimeClass<IPackageId>
{
public:
    WDPackageId(pugi::xml_node identity) : m_identity(identity) {}

    HRESULT STDMETHODCALLTYPE get_Name(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_Version(PackageVersion* value) override;
    HRESULT STDMETHODCALLTYPE get_Architecture(ProcessorArchitecture* value) override;
    HRESULT STDMETHODCALLTYPE get_ResourceId(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_Publisher(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_PublisherId(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_FullName(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_FamilyName(HSTRING* value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    std::string getPublisherHash(std::string publisher);
    
    pugi::xml_node m_identity;
};

class WDPackage : public RuntimeClass<IActivationFactory, IPackageStatics, IPackage, IPackage2, 
    IPackage3, IPackageWithMetadata, IPackage4>
{
public:
    WDPackage();

    static ComPtr<WDPackage> GetInstance()
    {
        static ComPtr<WDPackage> instance = Make<WDPackage>();
        return instance;
    }

    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;
    HRESULT STDMETHODCALLTYPE get_Current(IPackage** value) override;

    HRESULT STDMETHODCALLTYPE get_Id(IPackageId** value) override;
    HRESULT STDMETHODCALLTYPE get_InstalledLocation(::ABI::Windows::Storage::IStorageFolder** value) override;
    HRESULT STDMETHODCALLTYPE get_IsFramework(boolean* value) override;
    HRESULT STDMETHODCALLTYPE get_Dependencies(__FIVectorView_1_Windows__CApplicationModel__CPackage** value) override;

    HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_PublisherDisplayName(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_Description(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_Logo(IUriRuntimeClass** value) override;
    HRESULT STDMETHODCALLTYPE get_IsResourcePackage(boolean* value) override;
    HRESULT STDMETHODCALLTYPE get_IsBundle(boolean* value) override;
    HRESULT STDMETHODCALLTYPE get_IsDevelopmentMode(boolean* value) override;

    HRESULT STDMETHODCALLTYPE get_Status(IPackageStatus** value) override;
    HRESULT STDMETHODCALLTYPE get_InstalledDate(DateTime* value) override;
    HRESULT STDMETHODCALLTYPE GetAppListEntriesAsync(__FIAsyncOperation_1___FIVectorView_1_Windows__CApplicationModel__CCore__CAppListEntry** value) override;

    HRESULT STDMETHODCALLTYPE get_InstallDate(DateTime* value) override;
    HRESULT STDMETHODCALLTYPE GetThumbnailToken(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE Launch(HSTRING value) override;

    HRESULT STDMETHODCALLTYPE get_SignatureKind(PackageSignatureKind* value) override;
    HRESULT STDMETHODCALLTYPE get_IsOptional(boolean* value) override;
    HRESULT STDMETHODCALLTYPE VerifyContentIntegrityAsync(__FIAsyncOperation_1_boolean** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    std::filesystem::path m_app_dir;
    pugi::xml_document m_appx_manifest;
    bool m_init = false;
};
#endif