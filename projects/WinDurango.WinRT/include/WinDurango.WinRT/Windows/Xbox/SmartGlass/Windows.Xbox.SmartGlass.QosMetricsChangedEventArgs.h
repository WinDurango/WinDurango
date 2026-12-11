#pragma once
#include "Windows.Xbox.SmartGlass.QosMetricsChangedEventArgs.g.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    struct QosMetricsChangedEventArgs : QosMetricsChangedEventArgsT<QosMetricsChangedEventArgs>
    {
        QosMetricsChangedEventArgs() = default;

        winrt::Windows::Xbox::SmartGlass::QosMetrics Metrics();
    };
}
