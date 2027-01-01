#include "Windows.Xbox.SmartGlass.SmartGlassAuxiliaryStream.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    void SmartGlassAuxiliaryStream::Open()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Open");
        throw hresult_not_implemented();
    }
    void SmartGlassAuxiliaryStream::Close()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Close");
        throw hresult_not_implemented();
    }
    winrt::Windows::Storage::Streams::IBuffer SmartGlassAuxiliaryStream::Read(uint32_t maxBytes, winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStreamReadStats& readStats)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Read");
        throw hresult_not_implemented();
    }
    int32_t SmartGlassAuxiliaryStream::Write(winrt::Windows::Storage::Streams::IBuffer const& buffer, winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStreamWriteStats& writeStats)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Write");
        throw hresult_not_implemented();
    }
    winrt::event_token SmartGlassAuxiliaryStream::OnConnect(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStream, winrt::Windows::Foundation::IInspectable> const& handler)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnConnect");
        throw hresult_not_implemented();
    }
    void SmartGlassAuxiliaryStream::OnConnect(winrt::event_token const& token) noexcept
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnConnect(event_token)");
        throw hresult_not_implemented();
    }
    winrt::event_token SmartGlassAuxiliaryStream::OnReceive(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStream, winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStreamReadStats> const& handler)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnReceive");
        throw hresult_not_implemented();
    }
    void SmartGlassAuxiliaryStream::OnReceive(winrt::event_token const& token) noexcept
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnReceive(event_token)");
        throw hresult_not_implemented();
    }
    winrt::event_token SmartGlassAuxiliaryStream::OnSend(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStream, winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStreamWriteStats> const& handler)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnSend");
        throw hresult_not_implemented();
    }
    void SmartGlassAuxiliaryStream::OnSend(winrt::event_token const& token) noexcept
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnSend(event_token)");
        throw hresult_not_implemented();
    }
    winrt::event_token SmartGlassAuxiliaryStream::OnError(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStream, int32_t> const& handler)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnError");
        throw hresult_not_implemented();
    }
    void SmartGlassAuxiliaryStream::OnError(winrt::event_token const& token) noexcept
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OnError(event_token)");
        throw hresult_not_implemented();
    }
}
