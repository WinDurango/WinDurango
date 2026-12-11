#pragma once
#include "Windows.Xbox.SmartGlass.QosMetrics.g.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    struct QosMetrics : QosMetricsT<QosMetrics>
    {
        QosMetrics() = default;

        uint32_t CurrentVideoBitRate();
        uint32_t TargetVideoBitRate();
        uint32_t AverageRoundTripTime();
        bool MinimumThresholdExceeded();
    };
}
