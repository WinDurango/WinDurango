#include "Windows.Xbox.SmartGlass.SmartGlassMessageReceivedEventArgs.h"
#include "WinDurangoWinRT.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    hstring SmartGlassMessageReceivedEventArgs::Message()
    {
        p_wd->log.Warn("WinDurango::WinRT::Windows::Xbox::SmartGlass", "Unimplemented: Message");
        throw hresult_not_implemented();
    }
}
