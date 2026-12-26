#include "WDDataWriter.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDDataWriter::get_UnstoredBufferLength(uint32_t* value) 
{
    OutputDebugStringA("get_UnstoredBufferLength");
    if (!value)
    {
        return E_POINTER;
    }
    *value = (UINT32)m_data.size();
    return S_OK;
}

HRESULT WDDataWriter::get_UnicodeEncoding(UnicodeEncoding* value) 
{
    OutputDebugStringA("get_UnicodeEncoding");
    if (!value)
    {
        return E_POINTER;
    }
    *value = m_uni_enc;
    return S_OK;
}

HRESULT WDDataWriter::put_UnicodeEncoding(UnicodeEncoding value) 
{
    OutputDebugStringA("put_UnicodeEncoding");
    m_uni_enc = value;
    return S_OK;
}

HRESULT WDDataWriter::get_ByteOrder(ByteOrder* value) 
{
    OutputDebugStringA("get_ByteOrder");
    if (!value)
    {
        return E_POINTER;
    }
    *value = m_byte_order;
    return S_OK;
}

HRESULT WDDataWriter::put_ByteOrder(ByteOrder value) 
{
    OutputDebugStringA("put_ByteOrder");
    m_byte_order = value;
    return S_OK;
}

HRESULT WDDataWriter::WriteByte(BYTE value) 
{
    OutputDebugStringA("WriteByte");
    m_data.push_back(value);
    return S_OK;
}

HRESULT WDDataWriter::WriteBytes(UINT32 size, BYTE* value) 
{
    OutputDebugStringA("WriteBytes");
    m_data.insert(m_data.end(), value, value + size);
    return S_OK;
}

HRESULT WDDataWriter::WriteBuffer(IBuffer* buffer) 
{
    OutputDebugStringA("WriteBuffer stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteBufferRange(IBuffer* buffer, UINT32 start, UINT32 count) 
{
    OutputDebugStringA("WriteBufferRange stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteBoolean(boolean value) 
{
    OutputDebugStringA("WriteBoolean stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteGuid(GUID value) 
{
    OutputDebugStringA("WriteGuid stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteInt16(INT16 value) 
{
    OutputDebugStringA("WriteInt16 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteInt32(INT32 value) 
{
    OutputDebugStringA("WriteInt32 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteInt64(INT64 value) 
{
    OutputDebugStringA("WriteInt64 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteUInt16(UINT16 value) 
{
    OutputDebugStringA("WriteUInt16 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteUInt32(UINT32 value) 
{
    OutputDebugStringA("WriteUInt32 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteUInt64(UINT64 value) 
{
    OutputDebugStringA("WriteUInt64 stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteSingle(FLOAT value) 
{
    OutputDebugStringA("WriteSingle stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteDouble(DOUBLE value) 
{
    OutputDebugStringA("WriteDouble stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteDateTime(DateTime value) 
{
    OutputDebugStringA("WriteDateTime stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteTimeSpan(TimeSpan value) 
{
    OutputDebugStringA("WriteTimeSpan stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::WriteString(HSTRING value, UINT32* value_1) 
{
    OutputDebugStringA("WriteString stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::MeasureString(HSTRING value, UINT32* value_1) 
{
    OutputDebugStringA("MeasureString stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::StoreAsync(IAsyncOperation<UINT32>** value) 
{
    OutputDebugStringA("StoreAsync stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::FlushAsync(IAsyncOperation<bool>** value) 
{
    OutputDebugStringA("FlushAsync stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::DetachBuffer(IBuffer** value) 
{
    OutputDebugStringA("DetachBuffer");
    if (!value) 
    {
        return E_POINTER;
    }

    ComPtr<IBufferFactory> factory;
    HRESULT hr = RoGetActivationFactory(Wrappers::HStringReference(L"Windows.Storage.Streams.Buffer").Get(), IID_PPV_ARGS(&factory));
    if (FAILED(hr)) 
    {
        return hr;
    }

    ComPtr<IBuffer> buffer;
    HRESULT hr_1 = factory->Create((UINT32)m_data.size(), &buffer);
    if (FAILED(hr_1)) 
    {
        return hr_1;
    }

    ComPtr<::Windows::Storage::Streams::IBufferByteAccess> access;
    HRESULT hr_2 = buffer.As(&access);
    if (FAILED(hr_2)) 
    {
        return hr_2;
    }

    BYTE* result = nullptr;
    HRESULT hr_3 = access->Buffer(&result);
    if (FAILED(hr_3)) 
    {
        return hr_3;
    }

    memcpy(result, m_data.data(), m_data.size());
    buffer->put_Length((UINT32)m_data.size());
    m_data.clear();
    return buffer.CopyTo(value);
}

HRESULT WDDataWriter::DetachStream(IOutputStream** value) 
{
    OutputDebugStringA("DetachStream stubbed");
    return E_NOTIMPL;
}

HRESULT WDDataWriter::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.Storage.Streams.DataWriter", 34, className);
}

HRESULT WDDataWriter::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDDataWriterStatics::ActivateInstance(IInspectable** instance)
{
    return Make<WDDataWriter>().CopyTo(instance);
}

HRESULT WDDataWriterStatics::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.Storage.Streams.DataWriter", 34, className);
}

HRESULT WDDataWriterStatics::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}

#endif