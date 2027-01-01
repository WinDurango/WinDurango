#include "Windows.Xbox.SmartGlass.SmartGlassDirectSurface.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    hstring SmartGlassDirectSurface::AudioDeviceId()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: AudioDeviceId");
        throw hresult_not_implemented();
    }
    winrt::Windows::Foundation::Rect SmartGlassDirectSurface::Bounds()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Bounds");
        throw hresult_not_implemented();
    }
    winrt::Windows::Foundation::Rect SmartGlassDirectSurface::NativeBounds()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: NativeBounds");
        throw hresult_not_implemented();
    }
    winrt::Windows::Xbox::SmartGlass::QosSettings SmartGlassDirectSurface::QosSettings()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: QosSettings");
        throw hresult_not_implemented();
    }
    winrt::Windows::Xbox::SmartGlass::SmartGlassSensors SmartGlassDirectSurface::Sensors()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Sensors");
        throw hresult_not_implemented();
    }
    hstring SmartGlassDirectSurface::Id()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Id");
        throw hresult_not_implemented();
    }
    bool SmartGlassDirectSurface::Visible()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Visible");
        throw hresult_not_implemented();
    }
}
