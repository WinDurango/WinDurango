#include "WDJsonObject.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDJsonObject::GetNamedValue(HSTRING name, IJsonValue** value)
{
    OutputDebugStringA("GetNamedValue");
    return Lookup(name, value);
}

HRESULT WDJsonObject::SetNamedValue(HSTRING name, IJsonValue* value)
{
    OutputDebugStringA("SetNamedValue stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetNamedObject(HSTRING name, IJsonObject** value)
{
    OutputDebugStringA("GetNamedObject stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetNamedArray(HSTRING name, IJsonArray** value)
{
    OutputDebugStringA("GetNamedArray stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetNamedString(HSTRING name, HSTRING* value)
{
    OutputDebugStringA("GetNamedString stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetNamedNumber(HSTRING name, double* value)
{
    OutputDebugStringA("GetNamedNumber stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetNamedBoolean(HSTRING name, boolean* value)
{
    OutputDebugStringA("GetNamedBoolean stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::get_ValueType(JsonValueType* value)
{
    OutputDebugStringA("get_ValueType");
    if (!value) 
    {
        return E_POINTER;
    }
    *value = JsonValueType_Object;
    return S_OK;
}

HRESULT WDJsonObject::Stringify(HSTRING* value)
{
    OutputDebugStringA("Stringify");
    if (!value)
    {
        return E_POINTER;
    }

    nlohmann::json result = nlohmann::json::object();

    for (const auto& [key, item] : m_values) 
    {
        if (!item) 
        {
            continue;
        }

        JsonValueType type;
        HRESULT hr = item->get_ValueType(&type);

        if (FAILED(hr))
        {
            return hr;
        }

        nlohmann::json& out = result[winrt::to_string(key)];

        if (type == JsonValueType_Boolean)
        {
            boolean val = false;
            hr = item->GetBoolean(&val);

            if (FAILED(hr))
            {
                return hr;
            }

            out = (val != 0);
        }
        else if (type == JsonValueType_Number)
        {
            double val = 0;
            hr = item->GetNumber(&val);

            if (FAILED(hr))
            {
                return hr;
            }

            out = val;
        }
        else if (type == JsonValueType_String)
        {
            HSTRING val;
            hr = item->GetString(&val);

            if (FAILED(hr))
            {
                return hr;
            }

            std::string text = winrt::to_string(WindowsGetStringRawBuffer(val, nullptr));
            WindowsDeleteString(val);

            out = text;
        }
        else if (type != JsonValueType_Null)
        {
            HSTRING val;
            hr = item->Stringify(&val);

            if (FAILED(hr))
            {
                return hr;
            }

            std::string text = winrt::to_string(WindowsGetStringRawBuffer(val, nullptr));
            WindowsDeleteString(val);

            if (nlohmann::json::accept(text))
            {
                out = nlohmann::json::parse(text);
            }
        }
    }

    winrt::hstring h_result = winrt::to_hstring(result.dump());
    return WindowsCreateString(h_result.c_str(), h_result.size(), value);
}

HRESULT WDJsonObject::GetString(HSTRING* value)
{
    OutputDebugStringA("GetString stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetNumber(double* value)
{
    OutputDebugStringA("GetNumber stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetBoolean(boolean* value)
{
    OutputDebugStringA("GetBoolean stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetArray(IJsonArray** value)
{
    OutputDebugStringA("GetArray stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetObject(IJsonObject** value)
{
    OutputDebugStringA("GetObject stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::Lookup(HSTRING key, IJsonValue** value)
{
    OutputDebugStringA("Lookup");
    if (!value)
    {
        return E_POINTER;
    }

    *value = nullptr;

    auto iterator = m_values.find(WindowsGetStringRawBuffer(key, nullptr));

    if (iterator == m_values.end()) 
    {
        return E_BOUNDS;
    }

    return iterator->second.CopyTo(value);
}

HRESULT WDJsonObject::get_Size(uint32_t* value)
{
    OutputDebugStringA("get_Size stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::HasKey(HSTRING key, boolean* value)
{
    OutputDebugStringA("HasKey stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetView(__FIMapView_2_HSTRING_Windows__CData__CJson__CIJsonValue** value)
{
    OutputDebugStringA("GetView stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::Insert(HSTRING key, IJsonValue* value, boolean* value_1)
{
    OutputDebugStringA("Insert");
    if (!value_1)
    {
        return E_POINTER;
    }

    auto result = m_values.insert_or_assign(WindowsGetStringRawBuffer(key, nullptr), value);
    *value_1 = !result.second;
    return S_OK;
}

HRESULT WDJsonObject::Remove(HSTRING key)
{
    OutputDebugStringA("Remove stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::Clear()
{
    OutputDebugStringA("Clear stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonObject::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.Data.Json.JsonObject", 28, className);
}

HRESULT WDJsonObject::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDJsonObjectStatics::ActivateInstance(IInspectable** instance)
{
    return Make<WDJsonObject>().CopyTo(IID_PPV_ARGS(instance));
}

HRESULT WDJsonObjectStatics::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.Data.Json.JsonObject", 28, className);
}

HRESULT WDJsonObjectStatics::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}
#endif