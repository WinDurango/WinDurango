#pragma once
#include <windows.foundation.h>
#include <windows.data.json.h>
#include <windows.system.h>
#include <windows.ui.core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <windows.h>
#include <wrl.h>
#include <CoreWindow.h>
#include <nlohmann/json.hpp>
#include <vector>

using namespace Microsoft::WRL;
using namespace ABI::Windows::Foundation;
using namespace ABI::Windows::UI::Core;
using namespace ABI::Windows::System;
using namespace ABI::Windows::Data::Json;

#ifdef WINRT_CROSS_PLATFORM
/**
 * @note docs
 * https://github.com/wmliang/wdk-10/blob/master/Include/10.0.10586.0/winrt/windows.data.json.h#L630
 */
class WDJsonArray : public RuntimeClass<IJsonArray, IJsonValue, __FIVector_1_Windows__CData__CJson__CIJsonValue>
{
public:
    HRESULT STDMETHODCALLTYPE GetObjectAt(UINT32 index, IJsonObject** value) override;
    HRESULT STDMETHODCALLTYPE GetArrayAt(UINT32 index, IJsonArray** value) override;
    HRESULT STDMETHODCALLTYPE GetStringAt(UINT32 index, HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE GetNumberAt(UINT32 index, DOUBLE* value) override;
    HRESULT STDMETHODCALLTYPE GetBooleanAt(UINT32 index, boolean* value) override;

    HRESULT STDMETHODCALLTYPE get_ValueType(JsonValueType* value) override;
    HRESULT STDMETHODCALLTYPE Stringify(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE GetString(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE GetNumber(double* value) override;
    HRESULT STDMETHODCALLTYPE GetBoolean(boolean* value) override;
    HRESULT STDMETHODCALLTYPE GetArray(IJsonArray** value) override;
    HRESULT STDMETHODCALLTYPE GetObject(IJsonObject** value) override;

    HRESULT STDMETHODCALLTYPE GetAt(uint32_t index, IJsonValue** value) override;
    HRESULT STDMETHODCALLTYPE get_Size(uint32_t* value) override;
    HRESULT STDMETHODCALLTYPE GetView(__FIVectorView_1_Windows__CData__CJson__CIJsonValue** value) override;
    HRESULT STDMETHODCALLTYPE IndexOf(IJsonValue* item, uint32_t* index, boolean* value) override;
    HRESULT STDMETHODCALLTYPE SetAt(uint32_t index, IJsonValue* value) override;
    HRESULT STDMETHODCALLTYPE InsertAt(uint32_t index, IJsonValue* value) override;
    HRESULT STDMETHODCALLTYPE RemoveAt(uint32_t index) override;
    HRESULT STDMETHODCALLTYPE Append(IJsonValue* value) override;
    HRESULT STDMETHODCALLTYPE RemoveAtEnd() override;
    HRESULT STDMETHODCALLTYPE Clear() override;
    HRESULT STDMETHODCALLTYPE GetMany(uint32_t startIndex, uint32_t capacity, IJsonValue** items, uint32_t* value) override;
    HRESULT STDMETHODCALLTYPE ReplaceAll(uint32_t count, IJsonValue** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    std::vector<ComPtr<IJsonValue>> m_items;
};

class WDJsonArrayStatics : public RuntimeClass<RuntimeClassFlags<WinRtClassicComMix>, IActivationFactory>
{
public:
    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};
#endif