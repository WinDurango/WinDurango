#include "Windows.Xbox.SmartGlass.SmartGlassSensors.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    winrt::Windows::Devices::Sensors::Accelerometer SmartGlassSensors::Accelerometer()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Accelerometer");
        throw hresult_not_implemented();
    }
    winrt::Windows::Devices::Sensors::Compass SmartGlassSensors::Compass()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Compass");
        throw hresult_not_implemented();
    }
    winrt::Windows::Devices::Sensors::Gyrometer SmartGlassSensors::Gyrometer()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Gyrometer");
        throw hresult_not_implemented();
    }
    winrt::Windows::Devices::Sensors::Inclinometer SmartGlassSensors::Inclinometer()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Inclinometer");
        throw hresult_not_implemented();
    }
    winrt::Windows::Devices::Sensors::OrientationSensor SmartGlassSensors::OrientationSensor()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: OrientationSensor");
        throw hresult_not_implemented();
    }
}
