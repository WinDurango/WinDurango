#pragma once
#include <windows.foundation.h>
#include <windows.data.json.h>
#include <windows.system.h>
#include <windows.ui.core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <windows.h>
#include <wrl.h>
#include <windows.media.contentrestrictions.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.ContentRestrictions.h>
#include <nlohmann/json.hpp>

using namespace Microsoft::WRL;
using namespace ABI::Windows::Foundation;
using namespace ABI::Windows::System;
using namespace ABI::Windows::Media::ContentRestrictions;

#ifdef WINRT_CROSS_PLATFORM
class WDContentRestrictionsBrowsePolicy : public RuntimeClass<IContentRestrictionsBrowsePolicy>
{
public:
    HRESULT STDMETHODCALLTYPE get_GeographicRegion(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_MaxBrowsableAgeRating(IReference<UINT32>** value) override;
    HRESULT STDMETHODCALLTYPE get_PreferredAgeRating(IReference<UINT32>** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};

class WDRatedContentRestrictions : public RuntimeClass<IRatedContentRestrictions>
{
public:
    HRESULT STDMETHODCALLTYPE GetBrowsePolicyAsync(IAsyncOperation<ContentRestrictionsBrowsePolicy*>** value) override;
    HRESULT STDMETHODCALLTYPE GetRestrictionLevelAsync(IRatedContentDescription* ratedContentDescription, IAsyncOperation<ContentAccessRestrictionLevel>** value) override;
    HRESULT STDMETHODCALLTYPE RequestContentAccessAsync(IRatedContentDescription* ratedContentDescription, IAsyncOperation<bool>** value) override;
    HRESULT STDMETHODCALLTYPE add_RestrictionsChanged(IEventHandler<IInspectable*>* value, EventRegistrationToken* token) override;
    HRESULT STDMETHODCALLTYPE remove_RestrictionsChanged(EventRegistrationToken token) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};

class WDRatedContentRestrictionsStatics : public RuntimeClass<IActivationFactory, IRatedContentRestrictionsFactory>
{
public:
    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;
    HRESULT STDMETHODCALLTYPE CreateWithMaxAgeRating(UINT32 maxAgeRating, IRatedContentRestrictions** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};
#endif