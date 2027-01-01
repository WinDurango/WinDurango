#include "Windows.Xbox.SmartGlass.QosMetricsChangedEventArgs.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    winrt::Windows::Xbox::SmartGlass::QosMetrics QosMetricsChangedEventArgs::Metrics()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Metrics");
        throw hresult_not_implemented();
    }
}
