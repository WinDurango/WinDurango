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
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemAllocatePhysicalPages", L"TODO:", MB_OK | MB_ICONERROR);
    return FALSE;
}

BOOL XMemFreePhysicalPages(ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemFreePhysicalPages", L"TODO:", MB_OK | MB_ICONERROR);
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
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetWin32HeapName", L"TODO:", MB_OK | MB_ICONERROR);
    return FALSE;
}

BOOL XMemGetWin32HeapStatistics(HANDLE Heap, PWIN32_HEAP_STATISTICS Statistics)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetWin32HeapStatistics", L"TODO:", MB_OK | MB_ICONERROR);
    return FALSE;
}

BOOL XMemGetWorkingSetStatistics(DWORD WorkingSetFlags, PXMEM_WORKING_SET_STATISTICS Statistics)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemGetWorkingSetStatistics", L"TODO:", MB_OK | MB_ICONERROR);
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
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemMakeTag", L"TODO:", MB_OK | MB_ICONERROR);
    return 0;
}

PVOID XMemMapPhysicalPages(PVOID VirtualAddress, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemMapPhysicalPages", L"TODO:", MB_OK | MB_ICONERROR);
    return nullptr;
}

BOOL XMemMapPhysicalPagesScatter(PVOID *VirtualAddressArray, ULONG_PTR NumberOfPages, PULONG_PTR PageArray)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemMapPhysicalPagesScatter", L"TODO:", MB_OK | MB_ICONERROR);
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
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemSetOption", L"TODO:", MB_OK | MB_ICONERROR);
}

BOOL XMemSetWin32HeapName(HANDLE Heap, PCSTR Buffer, SIZE_T SizeOfBuffer)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemSetWin32HeapName", L"TODO:", MB_OK | MB_ICONERROR);
    return FALSE;
}

VOID XMemSetWin32HeapTrackingHooks(PHEAP_TRACK_ALLOC_ROUTINE AllocRoutine, PHEAP_TRACK_REALLOC_ROUTINE ReAllocRoutine, PHEAP_TRACK_FREE_ROUTINE FreeRoutine)
{
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemSetWin32HeapTrackingHooks", L"TODO:", MB_OK | MB_ICONERROR);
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
    MessageBoxW(nullptr, L"TODO: WinDurango::XMem::XMemVirtualQuery", L"TODO:", MB_OK | MB_ICONERROR);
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