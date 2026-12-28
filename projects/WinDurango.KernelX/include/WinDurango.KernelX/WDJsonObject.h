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
class WDJsonObject : public RuntimeClass<IJsonObject, IJsonValue, __FIMap_2_HSTRING_Windows__CData__CJson__CIJsonValue>
{
public:
    HRESULT STDMETHODCALLTYPE GetNamedValue(HSTRING name, IJsonValue** value) override;
    HRESULT STDMETHODCALLTYPE SetNamedValue(HSTRING name, IJsonValue* value) override;
    HRESULT STDMETHODCALLTYPE GetNamedObject(HSTRING name, IJsonObject** value) override;
    HRESULT STDMETHODCALLTYPE GetNamedArray(HSTRING name, IJsonArray** value) override;
    HRESULT STDMETHODCALLTYPE GetNamedString(HSTRING name, HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE GetNamedNumber(HSTRING name, double* value) override;
    HRESULT STDMETHODCALLTYPE GetNamedBoolean(HSTRING name, boolean* value) override;

    HRESULT STDMETHODCALLTYPE get_ValueType(JsonValueType* value) override;
    HRESULT STDMETHODCALLTYPE Stringify(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE GetString(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE GetNumber(double* value) override;
    HRESULT STDMETHODCALLTYPE GetBoolean(boolean* value) override;
    HRESULT STDMETHODCALLTYPE GetArray(IJsonArray** value) override;
    HRESULT STDMETHODCALLTYPE GetObject(IJsonObject** value) override;

    HRESULT STDMETHODCALLTYPE Lookup(HSTRING key, IJsonValue** value) override;
    HRESULT STDMETHODCALLTYPE get_Size(uint32_t* value) override;
    HRESULT STDMETHODCALLTYPE HasKey(HSTRING key, boolean* value) override;
    HRESULT STDMETHODCALLTYPE GetView(__FIMapView_2_HSTRING_Windows__CData__CJson__CIJsonValue** value) override;
    HRESULT STDMETHODCALLTYPE Insert(HSTRING key, IJsonValue* value, boolean* value_1) override;
    HRESULT STDMETHODCALLTYPE Remove(HSTRING key) override;
    HRESULT STDMETHODCALLTYPE Clear() override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    std::map<std::wstring, ComPtr<IJsonValue>> m_values;
};

class WDJsonObjectStatics : public RuntimeClass<RuntimeClassFlags<WinRtClassicComMix>, IActivationFactory>
{
public:
    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};
#endif