#include "WDJsonArray.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDJsonArray::GetObjectAt(UINT32 index, IJsonObject** value) 
{
    OutputDebugStringA("GetObjectAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetArrayAt(UINT32 index, IJsonArray** value) 
{
    OutputDebugStringA("GetArrayAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetStringAt(UINT32 index, HSTRING* value) 
{
    OutputDebugStringA("GetStringAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetNumberAt(UINT32 index, DOUBLE* value) 
{
    OutputDebugStringA("GetNumberAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetBooleanAt(UINT32 index, boolean* value) 
{
    OutputDebugStringA("GetBooleanAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::get_ValueType(JsonValueType* value) 
{
    OutputDebugStringA("get_ValueType");
    if (!value)
    {
        return E_POINTER;
    }

    *value = JsonValueType_Array;

    return S_OK;
}

HRESULT WDJsonArray::Stringify(HSTRING* value) 
{
    OutputDebugStringA("Stringify");
    if (!value)
    {
        return E_POINTER;
    }

    nlohmann::json result = nlohmann::json::array();

    for (const auto& item : m_items) 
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

        nlohmann::json out;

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
            } else
            {
                return E_FAIL;
            }
        }

        result.push_back(out);
    }

    winrt::hstring h_result = winrt::to_hstring(result.dump());
    return WindowsCreateString(h_result.c_str(), h_result.size(), value);
}

HRESULT WDJsonArray::GetString(HSTRING* value) 
{
    OutputDebugStringA("GetString stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetNumber(double* value) 
{
    OutputDebugStringA("GetNumber stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetBoolean(boolean* value) 
{
    OutputDebugStringA("GetBoolean stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetArray(IJsonArray** value) 
{
    OutputDebugStringA("GetArray stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetObject(IJsonObject** value) 
{
    OutputDebugStringA("GetObject stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetAt(uint32_t index, IJsonValue** value) 
{
    OutputDebugStringA("GetAt");
    if (!value)
    {
        return E_POINTER;
    }

    *value = nullptr;

    if (index >= m_items.size()) 
    {
        return E_BOUNDS;
    }

    return m_items[index].CopyTo(value);
}

HRESULT WDJsonArray::get_Size(uint32_t* value) 
{
    OutputDebugStringA("get_Size");
    if (!value) 
    {
        return E_POINTER;
    }

    *value = static_cast<uint32_t>(m_items.size());

    return S_OK;
}

HRESULT WDJsonArray::GetView(__FIVectorView_1_Windows__CData__CJson__CIJsonValue** value) 
{
    OutputDebugStringA("GetView stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::IndexOf(IJsonValue* item, uint32_t* index, boolean* value) 
{
    OutputDebugStringA("IndexOf stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::SetAt(uint32_t index, IJsonValue* value) 
{
    OutputDebugStringA("SetAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::InsertAt(uint32_t index, IJsonValue* value) 
{
    OutputDebugStringA("InsertAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::RemoveAt(uint32_t index) 
{
    OutputDebugStringA("RemoveAt stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::Append(IJsonValue* value) 
{
    OutputDebugStringA("Append");
    if (!value)
    {
        return E_POINTER;
    }

    m_items.emplace_back(value);

    return S_OK;
}

HRESULT WDJsonArray::RemoveAtEnd() 
{
    OutputDebugStringA("RemoveAtEnd stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::Clear() 
{
    OutputDebugStringA("Clear stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetMany(uint32_t startIndex, uint32_t capacity, IJsonValue** items, uint32_t* value) 
{
    OutputDebugStringA("GetMany stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::ReplaceAll(uint32_t count, IJsonValue** value) 
{
    OutputDebugStringA("ReplaceAll stubbed");
    return E_NOTIMPL;
}

HRESULT WDJsonArray::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.Data.Json.JsonArray", 27, className);
}

HRESULT WDJsonArray::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDJsonArrayStatics::ActivateInstance(IInspectable** instance)
{
    return Make<WDJsonArray>().CopyTo(IID_PPV_ARGS(instance));
}

HRESULT WDJsonArrayStatics::GetRuntimeClassName(HSTRING* className)
{
    return WindowsCreateString(L"Windows.Data.Json.JsonArray", 27, className);
}

HRESULT WDJsonArrayStatics::GetTrustLevel(TrustLevel* trustLevel)
{
    *trustLevel = BaseTrust;
    return S_OK;
}
#endif