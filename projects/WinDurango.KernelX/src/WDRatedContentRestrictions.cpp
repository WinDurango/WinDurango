#include "WDRatedContentRestrictions.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDRatedContentRestrictions::GetBrowsePolicyAsync(IAsyncOperation<ContentRestrictionsBrowsePolicy*>** value) 
{
    OutputDebugStringA("GetBrowsePolicyAsync stubbed");
    return E_NOTIMPL;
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