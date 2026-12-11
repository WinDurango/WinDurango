#include "Windows.Xbox.SmartGlass.SmartGlassDeviceWatcher.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    winrt::event_token SmartGlassDeviceWatcher::DeviceAdded(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassDeviceWatcher, winrt::Windows::Xbox::SmartGlass::SmartGlassDevice> const& handler)
    {
        return {};
    }
    void SmartGlassDeviceWatcher::DeviceAdded(winrt::event_token const& token) noexcept
    {

    }
    winrt::event_token SmartGlassDeviceWatcher::DeviceRemoved(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::Xbox::SmartGlass::SmartGlassDeviceWatcher, winrt::Windows::Xbox::SmartGlass::SmartGlassDevice> const& handler)
    {
        return {};
    }
    void SmartGlassDeviceWatcher::DeviceRemoved(winrt::event_token const& token) noexcept
    {

    }
}
