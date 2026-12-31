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
#include <windows.storage.streams.h>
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
class WDBuffer : public RuntimeClass<RuntimeClassFlags<WinRtClassicComMix>, IBuffer, ::Windows::Storage::Streams::IBufferByteAccess>
{
public:
    WDBuffer(UINT32 capacity) : m_data(capacity) {}

    HRESULT STDMETHODCALLTYPE get_Capacity(UINT32* value) override;
    HRESULT STDMETHODCALLTYPE get_Length(UINT32* value) override;
    HRESULT STDMETHODCALLTYPE put_Length(UINT32 value) override;
    HRESULT STDMETHODCALLTYPE Buffer(BYTE** value) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
private:
    std::vector<BYTE> m_data;
    UINT32 m_length = 0;
};

class WDBufferStatics : public RuntimeClass<IActivationFactory, IBufferStatics, IBufferFactory>
{
public:
    HRESULT STDMETHODCALLTYPE Create(UINT32 capacity, IBuffer** value) override;
    HRESULT STDMETHODCALLTYPE ActivateInstance(IInspectable** instance) override;
    
    HRESULT STDMETHODCALLTYPE CreateCopyFromMemoryBuffer(IMemoryBuffer* input, IBuffer** value) override;
    HRESULT STDMETHODCALLTYPE CreateMemoryBufferOverIBuffer(IBuffer* input, IMemoryBuffer** instance) override;

    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* className) override;
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* trustLevel) override;
};
#endif