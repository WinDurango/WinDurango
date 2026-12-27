#include "WDDataReader.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDDataReader::get_UnconsumedBufferLength(UINT32* value) 
{
    OutputDebugStringA("get_UnconsumedBufferLength");
    if (!value)
    {
        return E_POINTER;
    }

    *value = static_cast<UINT32>(m_data.size() - m_curr_pos);
    return S_OK;
}

HRESULT WDDataReader::get_UnicodeEncoding(UnicodeEncoding* value) 
{
    OutputDebugStringA("get_UnicodeEncoding");
    if (!value)
    {
        return E_POINTER;
    }
    *value = m_uni_enc;
    return S_OK;
}

HRESULT WDDataReader::put_UnicodeEncoding(UnicodeEncoding value) 
{
    OutputDebugStringA("put_UnicodeEncoding");
    m_uni_enc = value;
    return S_OK;
}

HRESULT WDDataReader::get_ByteOrder(ByteOrder* value) 
{
    OutputDebugStringA("get_ByteOrder");
    if (!value)
    {
        return E_POINTER;
    }
    *value = m_byte_order;
    return S_OK;
}

HRESULT WDDataReader::put_ByteOrder(ByteOrder value) 
{
    OutputDebugStringA("put_ByteOrder");
    m_byte_order = value;
    return S_OK;
}

HRESULT WDDataReader::get_InputStreamOptions(InputStreamOptions* value) 
{
    OutputDebugStringA("get_InputStreamOptions");
    if (!value)
    {
        return E_POINTER;
    }
    *value = m_input_stream;
    return S_OK;
}

HRESULT WDDataReader::put_InputStreamOptions(InputStreamOptions value) 
{
    OutputDebugStringA("put_InputStreamOptions");
    m_input_stream = value;
    return S_OK;
}

HRESULT WDDataReader::ReadByte(BYTE* value) 
{
    OutputDebugStringA("ReadByte");
    if (!value)
    {
        return E_POINTER;
    }

    if (m_curr_pos >= m_data.size())
    {
        return E_BOUNDS;
    }

    *value = m_data[m_curr_pos++];
    return S_OK;
}

HRESULT WDDataReader::ReadBytes(UINT32 size, BYTE* value) 
{
    OutputDebugStringA("ReadBytes");
    if (!value)
    {
        return E_POINTER;
    }

    if (size > (m_data.size() - m_curr_pos))
    {
        return E_BOUNDS;
    }

    if (size) 
    {
        memcpy(value, m_data.data() + m_curr_pos, size);
    }

    m_curr_pos += size;
    return S_OK;
}

HRESULT WDDataReader::ReadBuffer(UINT32 length, IBuffer** value) 
{
    OutputDebugStringA("ReadBuffer stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadBoolean(boolean* value) 
{
    OutputDebugStringA("ReadBoolean stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadGuid(GUID* value) 
{
    OutputDebugStringA("ReadGuid stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadInt16(INT16* value) 
{
    OutputDebugStringA("ReadInt16 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadInt32(INT32* value) 
{
    OutputDebugStringA("ReadInt32 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadInt64(INT64* value) 
{
    OutputDebugStringA("ReadInt64 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadUInt16(UINT16* value) 
{
    OutputDebugStringA("ReadUInt16 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadUInt32(UINT32* value) 
{
    OutputDebugStringA("ReadUInt32 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadUInt64(UINT64* value) 
{
    OutputDebugStringA("ReadUInt64 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadSingle(FLOAT* value) 
{
    OutputDebugStringA("ReadSingle stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadDouble(DOUBLE* value) 
{
    OutputDebugStringA("ReadDouble stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadString(UINT32 codeUnitCount, HSTRING* value) 
{
    OutputDebugStringA("ReadString");
    if (m_uni_enc != UnicodeEncoding_Utf8)
    {
        OutputDebugStringA("ReadString stubbed UNK");
        return E_NOTIMPL;
    }

    if (!value)
    {
        return E_POINTER;
    }

    if (codeUnitCount > (m_data.size() - m_curr_pos))
    {
        return E_BOUNDS;
    }

    std::string_view data((const char*)(m_data.data() + m_curr_pos), codeUnitCount);

    *value = static_cast<HSTRING>(winrt::detach_abi(winrt::to_hstring(data)));

    m_curr_pos += codeUnitCount;
    return S_OK;
}

HRESULT WDDataReader::ReadDateTime(DateTime* value) 
{
    OutputDebugStringA("ReadDateTime stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::ReadTimeSpan(TimeSpan* value) 
{
    OutputDebugStringA("ReadTimeSpan stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::LoadAsync(UINT32 count, IAsyncOperation<UINT32>** value) 
{
    OutputDebugStringA("LoadAsync stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::DetachBuffer(IBuffer** value) 
{
    OutputDebugStringA("DetachBuffer stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::DetachStream(IInputStream** value) 
{
    OutputDebugStringA("DetachStream stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReader::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.Storage.Streams.DataReader", 34, className);
}

HRESULT WDDataReader::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDDataReaderStatics::FromBuffer(IBuffer* buffer, IDataReader** value)
{
    OutputDebugStringA("FromBuffer");
    if (!value) 
    {
        return E_POINTER;
    }

    if (!buffer) 
    {
        return E_POINTER;
    }

    ComPtr<::Windows::Storage::Streams::IBufferByteAccess> access;

    HRESULT hr = buffer->QueryInterface(IID_PPV_ARGS(&access));
    if (FAILED(hr)) 
    {
        return hr;
    }

    UINT32 length = 0;

    HRESULT hr_1 = buffer->get_Length(&length);
    if (FAILED(hr_1)) {
        return hr_1;
    }

    BYTE* b_data = nullptr;

    HRESULT hr_2 = access->Buffer(&b_data);
    if (FAILED(hr_2)) 
    {
        return hr_2;
    }

    return Make<WDDataReader>(std::vector<BYTE>(b_data, b_data + length)).CopyTo(value);
}

HRESULT WDDataReaderStatics::ActivateInstance(IInspectable** instance)
{
    OutputDebugStringA("ActivateInstance stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataReaderStatics::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.Storage.Streams.DataReader", 34, className);
}

HRESULT WDDataReaderStatics::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}

#endif