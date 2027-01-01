#include "Windows.Xbox.SmartGlass.QosMetrics.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    uint32_t QosMetrics::CurrentVideoBitRate()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: CurrentVideoBitRate");
        throw hresult_not_implemented();
    }
    uint32_t QosMetrics::TargetVideoBitRate()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: TargetVideoBitRate");
        throw hresult_not_implemented();
    }
    uint32_t QosMetrics::AverageRoundTripTime()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: AverageRoundTripTime");
        throw hresult_not_implemented();
    }
    bool QosMetrics::MinimumThresholdExceeded()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: MinimumThresholdExceeded");
        throw hresult_not_implemented();
    }
}
