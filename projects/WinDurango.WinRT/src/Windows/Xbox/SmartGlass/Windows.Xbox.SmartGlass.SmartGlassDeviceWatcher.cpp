#include "Windows.Xbox.SmartGlass.SmartGlassDeviceWatcher.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    winrt::event_token SmartGlassDeviceWatcher::DeviceAdded(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassDeviceWatcher, winrt::Windows::Xbox::SmartGlass::SmartGlassDevice> const& handler)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: DeviceAdded");
        return {};
    }
    void SmartGlassDeviceWatcher::DeviceAdded(winrt::event_token const& token) noexcept
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: DeviceAdded(event_token)");
    }
    winrt::event_token SmartGlassDeviceWatcher::DeviceRemoved(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassDeviceWatcher, winrt::Windows::Xbox::SmartGlass::SmartGlassDevice> const& handler)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: DeviceRemoved");
        return {};
    }
    void SmartGlassDeviceWatcher::DeviceRemoved(winrt::event_token const& token) noexcept
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: DeviceRemoved(event_token)");
    }
}
