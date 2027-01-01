#include "Windows.Xbox.SmartGlass.SmartGlassDevice.h"
#include "Windows.Xbox.SmartGlass.SmartGlassDeviceCollection.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Xbox::SmartGlass::SmartGlassDevice> SmartGlassDevice::CreateFromIdAsync(hstring id)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: CreateFromIdAsync");
        return {};
    }
    winrt::Windows::Foundation::IAsyncOperation<winrt::Windows::Xbox::SmartGlass::SmartGlassDeviceCollection> SmartGlassDevice::FindAllAsync()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: FindAllAsync");
        return winrt::Make<winrt::Windows::Xbox::SmartGlass::SmartGlassDeviceCollection>();
    }
    hstring SmartGlassDevice::Id()
    {
        return L"0";
    }
    hstring SmartGlassDevice::DisplayName()
    {
        return L"SmartGlassDeviceDisplayName";
    }
    winrt::Windows::Xbox::SmartGlass::SmartGlassDirectSurface SmartGlassDevice::DirectSurface()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: DirectSurface");
        throw hresult_not_implemented();
    }
    winrt::Windows::Xbox::SmartGlass::SmartGlassHtmlSurface SmartGlassDevice::HtmlSurface()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: HtmlSurface");
        throw hresult_not_implemented();
    }
    winrt::Windows::Xbox::SmartGlass::SmartGlassTextEntrySurface SmartGlassDevice::TextEntrySurface()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: TextEntrySurface");
        throw hresult_not_implemented();
    }
    winrt::Windows::Xbox::System::User SmartGlassDevice::User()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: User");
        throw hresult_not_implemented();
    }
    winrt::Windows::Foundation::IAsyncAction SmartGlassDevice::SetActiveSurfaceAsync(winrt::Windows::Xbox::SmartGlass::ISmartGlassSurface surface)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: SetActiveSurfaceAsync");
        return {};
    }
    winrt::Windows::Xbox::SmartGlass::QosMetrics SmartGlassDevice::QosMetrics()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: QosMetrics");
        throw hresult_not_implemented();
    }
    winrt::event_token SmartGlassDevice::QosMetricsChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassDevice, winrt::Windows::Xbox::SmartGlass::QosMetricsChangedEventArgs> const& handler)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: QosMetricsChanged");
        return {};
    }
    void SmartGlassDevice::QosMetricsChanged(winrt::event_token const& token) noexcept
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: QosMetricsChanged(event_token)");
        throw hresult_not_implemented();
    }
    uint32_t SmartGlassDevice::DpiX()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: DpiX");
        return 0;
    }
    uint32_t SmartGlassDevice::DpiY()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: DpiY");
        return 0;
    }
    winrt::Windows::Xbox::SmartGlass::SmartGlassAuxiliaryStream SmartGlassDevice::AuxiliaryStream()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: AuxiliaryStream");
        throw hresult_not_implemented();
    }
}
