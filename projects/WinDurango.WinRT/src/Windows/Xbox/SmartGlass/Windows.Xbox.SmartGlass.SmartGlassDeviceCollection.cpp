#include "Windows.Xbox.SmartGlass.SmartGlassDeviceCollection.h"

namespace winrt::Windows::Xbox::SmartGlass::implementation
{
    winrt::Windows::Foundation::Collections::IIterator<winrt::Windows::Xbox::SmartGlass::SmartGlassDevice> SmartGlassDeviceCollection::First()
    {
        throw hresult_not_implemented();
    }
    winrt::Windows::Xbox::SmartGlass::SmartGlassDevice SmartGlassDeviceCollection::GetAt(uint32_t index)
    {
        throw hresult_not_implemented();
    }
    uint32_t SmartGlassDeviceCollection::Size()
    {
        return 0;
    }
    bool SmartGlassDeviceCollection::IndexOf(winrt::Windows::Xbox::SmartGlass::SmartGlassDevice const& value, uint32_t& index)
    {
        return false;
    }
    uint32_t SmartGlassDeviceCollection::GetMany(uint32_t startIndex, array_view<winrt::Windows::Xbox::SmartGlass::SmartGlassDevice> items)
    {
        return 0;
    }
}
