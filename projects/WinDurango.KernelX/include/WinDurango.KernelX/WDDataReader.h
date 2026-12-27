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
#include <vector>
#include <nlohmann/json.hpp>

using namespace Microsoft::WRL;
using namespace ABI::Windows::Foundation;
using namespace ABI::Windows::UI::Core;
using namespace ABI::Windows::System;
using namespace ABI::Windows::Data::Json;
using namespace ABI::Windows::Storage::Streams;

#ifdef WINRT_CROSS_PLATFORM
class WDDataReader : public RuntimeClass<IDataReader>
{
public:
    WDDataReader(std::vector<BYTE> data) : m_data(std::move(data)) {}

    HRESULT STDMETHODCALLTYPE get_UnconsumedBufferLength(UINT32* value) override;
    HRESULT STDMETHODCALLTYPE get_UnicodeEncoding(UnicodeEncoding* value) override;
    HRESULT STDMETHODCALLTYPE put_UnicodeEncoding(UnicodeEncoding value) override;
    HRESULT STDMETHODCALLTYPE get_ByteOrder(ByteOrder* value) override;
    HRESULT STDMETHODCALLTYPE put_ByteOrder(ByteOrder value) override;
    HRESULT STDMETHODCALLTYPE get_InputStreamOptions(InputStreamOptions* value) override;
    HRESULT STDMETHODCALLTYPE put_InputStreamOptions(InputStreamOptions value) override;
    HRESULT STDMETHODCALLTYPE ReadByte(BYTE* value) override;
    HRESULT STDMETHODCALLTYPE ReadBytes(UINT32 size, BYTE* value) override;
    HRESULT STDMETHODCALLTYPE ReadBuffer(UINT32 length, IBuffer** value) override;
    HRESULT STDMETHODCALLTYPE ReadBoolean(boolean* value) override;
    HRESULT STDMETHODCALLTYPE ReadGuid(GUID* value) override;
    HRESULT STDMETHODCALLTYPE ReadInt16(INT16* value) override;
    HRESULT STDMETHODCALLTYPE ReadInt32(INT32* value) override;
    HRESULT STDMETHODCALLTYPE ReadInt64(INT64* value) override;
    HRESULT STDMETHODCALLTYPE ReadUInt16(UINT16* value) override;
    HRESULT STDMETHODCALLTYPE ReadUInt32(UINT32* value) override;
    HRESULT STDMETHODCALLTYPE ReadUInt64(UINT64* value) override;
    HRESULT STDMETHODCALLTYPE ReadSingle(FLOAT* value) override;
    HRESULT STDMETHODCALLTYPE ReadDouble(DOUBLE* value) override;
    HRESULT STDMETHODCALLTYPE ReadString(UINT32 codeUnitCount, HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE ReadDateTime(DateTime* value) override;
    HRESULT STDMETHODCALLTYPE ReadTimeSpan(TimeSpan* value) override;
    HRESULT STDMETHODCALLTYPE LoadAsync(UINT32 count, IAsyncOperation<UINT32>** value) override;
    HRESULT STDMETHODCALLTYPE DetachBuffer(IBuffer** value) override;
    HRESULT STDMETHODCALLTYPE DetachStream(IInputStream** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    std::vector<BYTE> m_data;
    size_t m_curr_pos = 0;
    UnicodeEncoding m_uni_enc = UnicodeEncoding_Utf8;
    ByteOrder m_byte_order = ByteOrder_BigEndian;
    InputStreamOptions m_input_stream = InputStreamOptions_None;
};

class WDDataReaderStatics : public RuntimeClass<IActivationFactory, IDataReaderStatics>
{
public:
    HRESULT STDMETHODCALLTYPE FromBuffer(IBuffer* buffer, IDataReader** value) override;
    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};
#endif