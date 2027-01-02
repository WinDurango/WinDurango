#include "WinDurango.XMem.h"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    return TRUE;
}

HANDLE XMemCreateWin32Heap(ULONGLONG HeapFlags, PVOID baseAddress)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemCreateWin32Heap", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemDumpMemoryStats()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemDumpMemoryStats", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

BOOL XMemAllocatePhysicalPages(ULONGLONG flags, PULONG_PTR NumberOfPages, PULONG_PTR PageArray)
{
    winDurango->log.Log("WinDurango::XMem", "XMemAllocatePhysicalPages flags {:#x} NumberOfPages {} PageArray {} stubbed", 
        flags, static_cast<const void*>(NumberOfPages), static_cast<const void*>(PageArray));
    return FALSE;
}

BOOL XMemFreePhysicalPages(ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
{
    winDurango->log.Log("WinDurango::XMem", "XMemFreePhysicalPages NumberOfPages {} PageArray {} stubbed", 
        NumberOfPages, static_cast<const void*>(PageArray));
    return FALSE;
}

BOOL XMemGetFreePageStatistics()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetFreePageStatistics", L"TODO:", MB_OK | MB_ICONERROR);
    return FALSE;
}

PVOID XMemGetPartitionHandleAndId()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetPartitionHandleAndId", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemGetPhysicalMemoryLayout()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetPhysicalMemoryLayout", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemGetTitleHeap()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetTitleHeap", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

BOOL XMemGetWin32HeapName(HANDLE Heap, PSTR Buffer, SIZE_T SizeOfBuffer, PSIZE_T ReturnLength)
{
    winDurango->log.Log("WinDurango::XMem", "XMemGetWin32HeapName Heap {} Buffer {} SizeOfBuffer {} ReturnLength {} stubbed", 
        Heap, static_cast<const void*>(Buffer), SizeOfBuffer, static_cast<const void*>(ReturnLength));
    return FALSE;
}

BOOL XMemGetWin32HeapStatistics(HANDLE Heap, PWIN32_HEAP_STATISTICS Statistics)
{
    winDurango->log.Log("WinDurango::XMem", "XMemGetWin32HeapStatistics Heap {} Statistics {} stubbed", 
        Heap, static_cast<const void*>(Statistics));
    return FALSE;
}

BOOL XMemGetWorkingSetStatistics(DWORD WorkingSetFlags, PXMEM_WORKING_SET_STATISTICS Statistics)
{
    winDurango->log.Log("WinDurango::XMem", "XMemGetWorkingSetStatistics WorkingSetFlags {} stubbed", 
        WorkingSetFlags);
    return FALSE;
}

PVOID XMemGetWriteWatch()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetWriteWatch", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemHistoryData()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemHistoryData", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

BOOL XMemIsToolsMemAvailable()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemIsToolsMemAvailable", L"TODO:", MB_OK | MB_ICONERROR);
    return FALSE;
}

ULONGLONG XMemMakeTag(UINT32 Tag)
{
    winDurango->log.Log("WinDurango::XMem", "XMemMakeTag Tag {} stubbed", 
        Tag);
    return 0;
}

PVOID XMemMapPhysicalPages(PVOID VirtualAddress, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
{
    winDurango->log.Log("WinDurango::XMem", "XMemMapPhysicalPages VirtualAddress {} NumberOfPages {} PageArray {} stubbed", 
        VirtualAddress, NumberOfPages, static_cast<const void*>(PageArray));
    return nullptr;
}

BOOL XMemMapPhysicalPagesScatter(PVOID *VirtualAddressArray, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
{
    winDurango->log.Log("WinDurango::XMem", "XMemMapPhysicalPagesScatter VirtualAddressArray {} NumberOfPages {} PageArray {} stubbed", 
        static_cast<const void*>(VirtualAddressArray), NumberOfPages, static_cast<const void*>(PageArray));
    return FALSE;
}

PVOID XMemRegisterGraphicsMemoryConfiguration()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemRegisterGraphicsMemoryConfiguration", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemResetWriteWatch()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemResetWriteWatch", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemResumeWriteWatch()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemResumeWriteWatch", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

void XMemSetOption(XMEM_OPTION option)
{
    winDurango->log.Log("WinDurango::XMem", "XMemSetOption option {} stubbed", 
        static_cast<int>(option.Option));
}

BOOL XMemSetWin32HeapName(HANDLE Heap, PCSTR Buffer, SIZE_T SizeOfBuffer)
{
    winDurango->log.Log("WinDurango::XMem", "XMemSetWin32HeapName Heap {} Buffer {} SizeOfBuffer {} stubbed", 
        Heap, static_cast<const void*>(Buffer), SizeOfBuffer);
    return FALSE;
}

VOID XMemSetWin32HeapTrackingHooks(PHEAP_TRACK_ALLOC_ROUTINE AllocRoutine, PHEAP_TRACK_REALLOC_ROUTINE ReAllocRoutine, PHEAP_TRACK_FREE_ROUTINE FreeRoutine)
{
    winDurango->log.Log("WinDurango::XMem", "XMemSetWin32HeapTrackingHooks AllocRoutine {} ReAllocRoutine {} FreeRoutine {} stubbed", 
        reinterpret_cast<const void*>(AllocRoutine), reinterpret_cast<const void*>(ReAllocRoutine), reinterpret_cast<const void*>(FreeRoutine));
}

PVOID XMemSetWinHttpHooks()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemSetWinHttpHooks", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemTransferMemory()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemTransferMemory", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

PVOID XMemVirtualAlloc()
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemVirtualAlloc", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

BOOL XMemVirtualQuery(HANDLE Process, PVOID Address, PXMEM_BASIC_INFORMATION Buffer)
{
    winDurango->log.Log("WinDurango::XMem", "XMemVirtualQuery Process {} Address {} Buffer {} stubbed", 
        Process, Address, static_cast<const void*>(Buffer));
    return FALSE;
}

// PC Exports
#define KERNELX_EXPORT(Name) __pragma(comment(linker, "/export:" #Name "==kernelx.." #Name))
#define KERNELX_EXPORT_ORDINAL(Name, Ordinal)                                                                         \
    __pragma(comment(linker, "/export:" #Name "=kernelx." #Name ",@" #Ordinal))
#define KERNELX_EXPORT_ORDINAL_PRIVATE(Name, Ordinal)                                                                 \
    __pragma(comment(linker, "/export:" #Name "=kernelx." #Name ",@" #Ordinal ",NONAME"))

KERNELX_EXPORT_ORDINAL_PRIVATE(XMemAlloc, 1)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemAllocDefault, 2)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemFree, 6)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemFreeDefault, 7)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemGetAllocationHysteresis, 9)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemGetAllocationStatistics, 10)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemPreallocateFreeSpace, 24)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemSetAllocationHooks, 28)
KERNELX_EXPORT_ORDINAL_PRIVATE(XMemSetAllocationHysteresis, 29)