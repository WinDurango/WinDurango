#pragma once
#include "Windows.Xbox.SmartGlass.QosSettings.g.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    struct QosSettings : QosSettingsT<QosSettings>
    {
        QosSettings() = default;

        uint32_t PreferredVideoBitRate();
        void PreferredVideoBitRate(uint32_t value);
        uint32_t MinimumVideoBitRate();
        void MinimumVideoBitRate(uint32_t value);
        void ResetToDefaults();
    };
}
