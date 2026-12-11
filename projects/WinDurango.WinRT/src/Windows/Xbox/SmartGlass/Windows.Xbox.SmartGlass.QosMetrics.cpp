#include "Windows.Xbox.SmartGlass.QosMetrics.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    uint32_t QosMetrics::CurrentVideoBitRate()
    {
        throw hresult_not_implemented();
    }
    uint32_t QosMetrics::TargetVideoBitRate()
    {
        throw hresult_not_implemented();
    }
    uint32_t QosMetrics::AverageRoundTripTime()
    {
        throw hresult_not_implemented();
    }
    bool QosMetrics::MinimumThresholdExceeded()
    {
        throw hresult_not_implemented();
    }
}
