#pragma once
#include <windows.h>
#include "WinDurango.Common/WinDurango.h"

extern std::shared_ptr<wd::common::WinDurango> winDurango;

typedef enum _XMEM_OPTIONS    
{  
    eXMEMOPT_VALIDATE_XMEMALLOC = 0x1,  
    eXMEMOPT_XMEMALLOCDEFAULT_TAG_VIRTUALALLOC = 0x2,  
    eXMEMOPT_RAISE_HEAPFREE_CALLBACK_ON_REALLOC = 0x3,  
    eXMEMOPT_XMEMALLOCDEFAULT_DISABLEPAGESIZEDEMOTION = 0x4,  
    eXMEMOPT_XMEMALLOCDEFAULT_TRAPUSEAFTERFREE = 0x5,  
    eXMEMOPT_XMEMALLOCDEFAULT_USE64KPAGES = 0x6,
    eXMEMOPT_ALLOW_WRITEABLE_FILEMAPPINGS = 0x7,
    eXMEMOPT_MAX = 0xFFFF,
} XMEM_OPTIONS;

typedef struct XMEM_OPTION {  
    XMEM_OPTIONS Option;  
    union  
    {  
        BOOL Bool;  
        UINT64 Int;  
        PVOID Pointer;  
    } u;  
} XMEM_OPTION;

/**
 * @note https://docs.xbox.com/reference/system/xmem/structs/win32_heap_statistics
 */
typedef struct _XMEM_WIN32_HEAP_STATISTICS {
    SIZE_T SegmentCommitSize;
    SIZE_T LargeAllocCommitSize;
    SIZE_T reserved[6];
} WIN32_HEAP_STATISTICS, *PWIN32_HEAP_STATISTICS;

typedef struct _XMEM_WORKING_SET_STATISTICS
{
    /**
     * @todo impl
     */
} XMEM_WORKING_SET_STATISTICS, *PXMEM_WORKING_SET_STATISTICS;

typedef struct _XMEM_BASIC_INFORMATION
{
    /**
     * @todo impl
     */
} XMEM_BASIC_INFORMATION, *PXMEM_BASIC_INFORMATION;

typedef PVOID XMEMALLOC_ROUTINE(SIZE_T Size, ULONGLONG Attributes);
typedef XMEMALLOC_ROUTINE *PXMEMALLOC_ROUTINE;

typedef VOID XMEMFREE_ROUTINE(PVOID Address, ULONGLONG Attributes);
typedef XMEMFREE_ROUTINE *PXMEMFREE_ROUTINE;

typedef void HEAP_TRACK_ALLOC_ROUTINE(HANDLE Heap, DWORD Flags, SIZE_T Size, PVOID Addr);
typedef HEAP_TRACK_ALLOC_ROUTINE *PHEAP_TRACK_ALLOC_ROUTINE;

typedef void HEAP_TRACK_REALLOC_ROUTINE(HANDLE Heap, DWORD Flags, SIZE_T Size, PVOID OldAddr, PVOID NewAddr);
typedef HEAP_TRACK_REALLOC_ROUTINE *PHEAP_TRACK_REALLOC_ROUTINE;

typedef void HEAP_TRACK_FREE_ROUTINE(HANDLE Heap, DWORD Flags, PVOID Addr);
typedef HEAP_TRACK_FREE_ROUTINE *PHEAP_TRACK_FREE_ROUTINE;

/**
 * Docs:
 * https://docs.xbox.com/reference/system/xmem/functions/xmemalloc_routine
 */
HANDLE XMemCreateWin32Heap(ULONGLONG HeapFlags, PVOID baseAddress);
/**
 * @todo fix signature
 */
PVOID XMemDumpMemoryStats();
/**
 * @note the first one is a flag and is prob a ULONGLONG bc the other flag types are a ULONGLONG.
 */
BOOL XMemAllocatePhysicalPages(ULONGLONG flags, PULONG_PTR NumberOfPages, PULONG_PTR PageArray);
BOOL XMemFreePhysicalPages(ULONG_PTR NumberOfPages, PULONG_PTR PageArray);
BOOL XMemGetFreePageStatistics();
/**
 * @todo idk what these ones are supposed to be so impl at some point
 */
PVOID XMemGetPartitionHandleAndId();
PVOID XMemGetPhysicalMemoryLayout();

PVOID XMemGetTitleHeap();
BOOL XMemGetWin32HeapName(HANDLE Heap, PSTR Buffer, SIZE_T SizeOfBuffer, PSIZE_T ReturnLength);
BOOL XMemGetWin32HeapStatistics(HANDLE Heap, PWIN32_HEAP_STATISTICS Statistics);
BOOL XMemGetWorkingSetStatistics(DWORD WorkingSetFlags, PXMEM_WORKING_SET_STATISTICS Statistics);

/**
 * @todo fix signature
 */
PVOID XMemGetWriteWatch();
PVOID XMemHistoryData();

BOOL XMemIsToolsMemAvailable();
ULONGLONG XMemMakeTag(UINT32 Tag);
PVOID XMemMapPhysicalPages(PVOID VirtualAddress, ULONG_PTR NumberOfPages, PULONG_PTR PageArray);
BOOL XMemMapPhysicalPagesScatter(PVOID *VirtualAddressArray, ULONG_PTR NumberOfPages, PULONG_PTR PageArray);

/**
 * @todo fix signature
 */
PVOID XMemRegisterGraphicsMemoryConfiguration();
PVOID XMemResetWriteWatch();
PVOID XMemResumeWriteWatch();

void XMemSetOption(XMEM_OPTION option);
BOOL XMemSetWin32HeapName(HANDLE Heap, PCSTR Buffer, SIZE_T SizeOfBuffer);
VOID XMemSetWin32HeapTrackingHooks(PHEAP_TRACK_ALLOC_ROUTINE AllocRoutine, PHEAP_TRACK_REALLOC_ROUTINE ReAllocRoutine, PHEAP_TRACK_FREE_ROUTINE FreeRoutine);
/**
 * @todo fix signature
 */
PVOID XMemSetWinHttpHooks();
PVOID XMemTransferMemory();
PVOID XMemVirtualAlloc();

BOOL XMemVirtualQuery(HANDLE Process, PVOID Address, PXMEM_BASIC_INFORMATION Buffer);