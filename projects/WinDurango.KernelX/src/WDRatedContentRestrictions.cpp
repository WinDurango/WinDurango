#include "WDRatedContentRestrictions.h"

#ifdef WINRT_CROSS_PLATFORM
winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Media::ContentRestrictions::ContentRestrictionsBrowsePolicy> WDGetBrowsePolicyAsync()
{
    ComPtr<WDContentRestrictionsBrowsePolicy> browse_policy = Make<WDContentRestrictionsBrowsePolicy>();
    co_return winrt::Windows::Media::ContentRestrictions::ContentRestrictionsBrowsePolicy{
        static_cast<IContentRestrictionsBrowsePolicy*>(browse_policy.Detach()), winrt::take_ownership_from_abi };
}

HRESULT WDContentRestrictionsBrowsePolicy::get_GeographicRegion(HSTRING* value) 
{
    OutputDebugStringA("get_GeographicRegion");
    return WindowsCreateString(L"AU", 2, value);
}

HRESULT WDContentRestrictionsBrowsePolicy::get_MaxBrowsableAgeRating(IReference<UINT32>** value) 
{
    OutputDebugStringA("get_MaxBrowsableAgeRating");
    if (!value)
    {
        return E_POINTER;
    }

    *value = nullptr;

    return S_OK;
}

HRESULT WDContentRestrictionsBrowsePolicy::get_PreferredAgeRating(IReference<UINT32>** value) 
{
    OutputDebugStringA("get_PreferredAgeRating");
    if (!value)
    {
        return E_POINTER;
    }

    *value = nullptr;
    
    return S_OK;
}

HRESULT WDContentRestrictionsBrowsePolicy::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.Media.ContentRestrictions.ContentRestrictionsBrowsePolicy", 65, className);
}

HRESULT WDContentRestrictionsBrowsePolicy::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDRatedContentRestrictions::GetBrowsePolicyAsync(IAsyncOperation<ContentRestrictionsBrowsePolicy*>** value) 
{
    OutputDebugStringA("GetBrowsePolicyAsync");
    if (!value)
    {
        return E_POINTER;
    }

    auto res = WDGetBrowsePolicyAsync();

    *reinterpret_cast<void**>(value) = winrt::detach_abi(res);
    return S_OK;
}

HRESULT WDRatedContentRestrictions::GetRestrictionLevelAsync(IRatedContentDescription* ratedContentDescription, IAsyncOperation<ContentAccessRestrictionLevel>** value) 
{
    OutputDebugStringA("GetRestrictionLevelAsync stubbed");
    return E_NOTIMPL;
}

HRESULT WDRatedContentRestrictions::RequestContentAccessAsync(IRatedContentDescription* ratedContentDescription, IAsyncOperation<bool>** value) 
{
    OutputDebugStringA("RequestContentAccessAsync stubbed");
    return E_NOTIMPL;
}

/**
 * @note Even though it returns an S_OK, we should impl this at some point
 */
HRESULT WDRatedContentRestrictions::add_RestrictionsChanged(IEventHandler<IInspectable*>* value, EventRegistrationToken* token) 
{
    OutputDebugStringA("add_RestrictionsChanged stubbed");
    token->value = 1;
    return S_OK;
}

HRESULT WDRatedContentRestrictions::remove_RestrictionsChanged(EventRegistrationToken token) 
{
    OutputDebugStringA("remove_RestrictionsChanged stubbed");
    return S_OK;
}

HRESULT WDRatedContentRestrictions::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.Media.ContentRestrictions.RatedContentRestrictions", 58, className);
}

HRESULT WDRatedContentRestrictions::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDRatedContentRestrictionsStatics::ActivateInstance(IInspectable** instance) 
{
    OutputDebugStringA("WDRatedContentRestrictionsStatics ActivateInstance");
    return Make<WDRatedContentRestrictions>().CopyTo(instance);
}

HRESULT WDRatedContentRestrictionsStatics::CreateWithMaxAgeRating(UINT32 maxAgeRating, IRatedContentRestrictions** value) 
{
    OutputDebugStringA("CreateWithMaxAgeRating");
    return Make<WDRatedContentRestrictions>().CopyTo(value);
}

HRESULT WDRatedContentRestrictionsStatics::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.Media.ContentRestrictions.RatedContentRestrictions", 58, className);
}

HRESULT WDRatedContentRestrictionsStatics::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}
#endif