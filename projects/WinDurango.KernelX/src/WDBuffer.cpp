#include "WDBuffer.h"

#ifdef WINRT_CROSS_PLATFORM
HRESULT WDBuffer::get_Capacity(UINT32* value)
{
    OutputDebugStringA("get_Capacity");

    if (!value)
    {
        return E_POINTER;
    }

    *value = static_cast<UINT32>(m_data.size());

    return S_OK;
}

HRESULT WDBuffer::get_Length(UINT32* value)
{
    OutputDebugStringA("get_Length");

    if (!value)
    {
        return E_POINTER;
    }

    *value = m_length;

    return S_OK;
}

HRESULT WDBuffer::put_Length(UINT32 value)
{
    OutputDebugStringA("put_Length");

    if (value > m_data.size())
    {
        return E_INVALIDARG;
    }

    m_length = value;

    return S_OK;
}

HRESULT WDBuffer::Buffer(BYTE** value)
{
    OutputDebugStringA("Buffer");

    if (!value)
    {
        return E_POINTER;
    }

    *value = m_data.data();

    return S_OK;
}

HRESULT WDBuffer::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.Storage.Streams.Buffer", 30, className);
}

HRESULT WDBuffer::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}

HRESULT WDBufferStatics::Create(UINT32 capacity, IBuffer** value)
{
    auto buffer = Make<WDBuffer>(capacity);

    if (!buffer) 
    {
        return E_OUTOFMEMORY;
    }

    return buffer.CopyTo(value);
}

HRESULT WDBufferStatics::ActivateInstance(IInspectable** instance)
{
    OutputDebugStringA("ActivateInstance stubbed");
    return E_NOTIMPL;
}

HRESULT WDBufferStatics::CreateCopyFromMemoryBuffer(IMemoryBuffer* input, IBuffer** value) 
{
    OutputDebugStringA("CreateCopyFromMemoryBuffer stubbed");
    return E_NOTIMPL;
}

HRESULT WDBufferStatics::CreateMemoryBufferOverIBuffer(IBuffer* input, IMemoryBuffer** instance) 
{
    OutputDebugStringA("CreateMemoryBufferOverIBuffer stubbed");
    return E_NOTIMPL;
}

HRESULT WDBufferStatics::GetRuntimeClassName(HSTRING* className) 
{
    return WindowsCreateString(L"Windows.Storage.Streams.Buffer", 30, className);
}

HRESULT WDBufferStatics::GetTrustLevel(TrustLevel* trustLevel) 
{
    *trustLevel = BaseTrust;
    return S_OK;
}
#endif