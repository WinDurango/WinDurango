#pragma once
#include <windows.foundation.h>
#include <windows.data.json.h>
#include <windows.system.h>
#include <windows.ui.core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <windows.h>
#include <wrl.h>
#include <wrl/wrappers/corewrappers.h>
#include <CoreWindow.h>
#include <roapi.h>
#include <robuffer.h>
#include <string>
#include <nlohmann/json.hpp>

using namespace Microsoft::WRL;
using namespace ABI::Windows::Foundation;
using namespace ABI::Windows::UI::Core;
using namespace ABI::Windows::System;
using namespace ABI::Windows::Data::Json;
using namespace ABI::Windows::Storage::Streams;

#ifdef WINRT_CROSS_PLATFORM
class WDDataWriter : public RuntimeClass<IDataWriter>
{
public:
    HRESULT STDMETHODCALLTYPE get_UnstoredBufferLength(uint32_t* value) override;
    HRESULT STDMETHODCALLTYPE get_UnicodeEncoding(UnicodeEncoding* value) override;
    HRESULT STDMETHODCALLTYPE put_UnicodeEncoding(UnicodeEncoding value) override;
    HRESULT STDMETHODCALLTYPE get_ByteOrder(ByteOrder* value) override;
    HRESULT STDMETHODCALLTYPE put_ByteOrder(ByteOrder value) override;
    HRESULT STDMETHODCALLTYPE WriteByte(BYTE value) override;
    HRESULT STDMETHODCALLTYPE WriteBytes(UINT32 size, BYTE* value) override;
    HRESULT STDMETHODCALLTYPE WriteBuffer(IBuffer* buffer) override;
    HRESULT STDMETHODCALLTYPE WriteBufferRange(IBuffer* buffer, UINT32 start, UINT32 count) override;
    HRESULT STDMETHODCALLTYPE WriteBoolean(boolean value) override;
    HRESULT STDMETHODCALLTYPE WriteGuid(GUID value) override;
    HRESULT STDMETHODCALLTYPE WriteInt16(INT16 value) override;
    HRESULT STDMETHODCALLTYPE WriteInt32(INT32 value) override;
    HRESULT STDMETHODCALLTYPE WriteInt64(INT64 value) override;
    HRESULT STDMETHODCALLTYPE WriteUInt16(UINT16 value) override;
    HRESULT STDMETHODCALLTYPE WriteUInt32(UINT32 value) override;
    HRESULT STDMETHODCALLTYPE WriteUInt64(UINT64 value) override;
    HRESULT STDMETHODCALLTYPE WriteSingle(FLOAT value) override;
    HRESULT STDMETHODCALLTYPE WriteDouble(DOUBLE value) override;
    HRESULT STDMETHODCALLTYPE WriteDateTime(DateTime value) override;
    HRESULT STDMETHODCALLTYPE WriteTimeSpan(TimeSpan value) override;
    HRESULT STDMETHODCALLTYPE WriteString(HSTRING value, UINT32* value_1) override;
    HRESULT STDMETHODCALLTYPE MeasureString(HSTRING value, UINT32* value_1) override;
    HRESULT STDMETHODCALLTYPE StoreAsync(IAsyncOperation<UINT32>** value) override;
    HRESULT STDMETHODCALLTYPE FlushAsync(IAsyncOperation<bool>** value) override;
    HRESULT STDMETHODCALLTYPE DetachBuffer(IBuffer** value) override;
    HRESULT STDMETHODCALLTYPE DetachStream(IOutputStream** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    std::vector<BYTE> m_data;
    UnicodeEncoding m_uni_enc = UnicodeEncoding_Utf8;
    ByteOrder m_byte_order = ByteOrder_BigEndian;
};

class WDDataWriterStatics : public RuntimeClass<IActivationFactory>
{
public:
    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};
#endif