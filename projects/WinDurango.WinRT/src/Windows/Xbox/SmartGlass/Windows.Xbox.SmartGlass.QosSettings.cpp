#include "Windows.Xbox.SmartGlass.QosSettings.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    uint32_t QosSettings::PreferredVideoBitRate()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: PreferredVideoBitRate");
        throw hresult_not_implemented();
    }
    void QosSettings::PreferredVideoBitRate(uint32_t value)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: PreferredVideoBitRate");
        throw hresult_not_implemented();
    }
    uint32_t QosSettings::MinimumVideoBitRate()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: MinimumVideoBitRate");
        throw hresult_not_implemented();
    }
    void QosSettings::MinimumVideoBitRate(uint32_t value)
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: MinimumVideoBitRate(uint32_t)");
        throw hresult_not_implemented();
    }
    void QosSettings::ResetToDefaults()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: ResetToDefaults");
        throw hresult_not_implemented();
    }
}
