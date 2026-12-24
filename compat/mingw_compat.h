/*
 * mingw_compat.h - compatibility shims for the legacy MinGW.org toolchain.
 *
 * MALFORGE targets modern Windows APIs, but the classic MinGW.org GCC 6.3
 * (C:\MinGW) ships a w32api snapshot older than several of those APIs and
 * does not provide <winternl.h>.  Modern MinGW-w64 (MSYS2, WinLibs) and MSVC
 * have all of these definitions, so the workarounds below only activate for
 * MinGW.org (__MINGW32__ defined, __MINGW64_VERSION_MAJOR undefined).
 *
 * This header is force-included by CMake for MinGW builds.
 */
#ifndef MALFORGE_MINGW_COMPAT_H
#define MALFORGE_MINGW_COMPAT_H

#if defined(__MINGW32__) && !defined(__MINGW64_VERSION_MAJOR) && !defined(__MINGW64__)
#define MALFORGE_LEGACY_MINGW 1

/* Make the w32api headers expose everything they know about Windows 7/8. */
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0602
#elif _WIN32_WINNT < 0x0602
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0602
#endif

#ifndef WINVER
#define WINVER 0x0602
#elif WINVER < 0x0602
#undef WINVER
#define WINVER 0x0602
#endif

#ifndef _WIN32_IE
#define _WIN32_IE 0x0600
#endif

#include <stddef.h>
#include <winsock2.h>
#include <windows.h>
#include <winerror.h>
#include <wincrypt.h>
#include <psapi.h>
#include <ntdef.h>

/* ------------------------------------------------------------------ */
/* <winternl.h> replacements (the legacy w32api does not ship it)      */
/* ------------------------------------------------------------------ */

#ifndef MALFORGE_PROCESSINFOCLASS_DEFINED
#define MALFORGE_PROCESSINFOCLASS_DEFINED
typedef DWORD PROCESSINFOCLASS;
typedef PROCESSINFOCLASS *PPROCESSINFOCLASS;
#endif

#ifndef MALFORGE_RTL_OSVERSIONINFOW_DEFINED
#define MALFORGE_RTL_OSVERSIONINFOW_DEFINED
typedef OSVERSIONINFOW RTL_OSVERSIONINFOW, *PRTL_OSVERSIONINFOW;
#endif

#ifndef STATUS_SUCCESS
#define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
#endif

/* ------------------------------------------------------------------ */
/* Processor topology APIs (Windows 7+)                                */
/* ------------------------------------------------------------------ */

#ifndef MALFORGE_LOGICAL_PROCESSOR_TYPES_DEFINED
#define MALFORGE_LOGICAL_PROCESSOR_TYPES_DEFINED

typedef enum _LOGICAL_PROCESSOR_RELATIONSHIP {
    RelationProcessorCore = 0,
    RelationNumaNode,
    RelationCache,
    RelationProcessorPackage,
    RelationGroup,
    RelationProcessorDie,
    RelationNumaNodeEx,
    RelationProcessorModule,
    RelationAll = 0xffff
} LOGICAL_PROCESSOR_RELATIONSHIP;

typedef enum _PROCESSOR_CACHE_TYPE {
    CacheUnified = 0,
    CacheInstruction,
    CacheData,
    CacheTrace,
    CacheUnknown
} PROCESSOR_CACHE_TYPE;

typedef struct _CACHE_DESCRIPTOR {
    BYTE Level;
    BYTE Associativity;
    WORD LineSize;
    DWORD Size;
    PROCESSOR_CACHE_TYPE Type;
} CACHE_DESCRIPTOR, *PCACHE_DESCRIPTOR;

typedef struct _SYSTEM_LOGICAL_PROCESSOR_INFORMATION {
    ULONG_PTR ProcessorMask;
    LOGICAL_PROCESSOR_RELATIONSHIP Relationship;
    union {
        struct {
            BYTE Flags;
        } ProcessorCore;
        struct {
            DWORD NodeNumber;
        } NumaNode;
        CACHE_DESCRIPTOR Cache;
        ULONGLONG Reserved[2];
    };
} SYSTEM_LOGICAL_PROCESSOR_INFORMATION, *PSYSTEM_LOGICAL_PROCESSOR_INFORMATION;

typedef ULONG_PTR KAFFINITY, *PKAFFINITY;

typedef struct _GROUP_AFFINITY {
    KAFFINITY Mask;
    WORD Group;
    WORD Reserved[3];
} GROUP_AFFINITY, *PGROUP_AFFINITY;

typedef struct _PROCESSOR_RELATIONSHIP {
    BYTE Flags;
    BYTE EfficiencyClass;
    BYTE Reserved[20];
    WORD GroupCount;
    GROUP_AFFINITY GroupMask[ANYSIZE_ARRAY];
} PROCESSOR_RELATIONSHIP, *PPROCESSOR_RELATIONSHIP;

typedef struct _NUMA_NODE_RELATIONSHIP {
    DWORD NodeNumber;
    BYTE Reserved[18];
    WORD GroupCount;
    union {
        GROUP_AFFINITY GroupMask;
        GROUP_AFFINITY GroupMasks[ANYSIZE_ARRAY];
    };
} NUMA_NODE_RELATIONSHIP, *PNUMA_NODE_RELATIONSHIP;

typedef struct _CACHE_RELATIONSHIP {
    BYTE Level;
    BYTE Associativity;
    WORD LineSize;
    DWORD CacheSize;
    PROCESSOR_CACHE_TYPE Type;
    BYTE Reserved[18];
    WORD GroupCount;
    union {
        GROUP_AFFINITY GroupMask;
        GROUP_AFFINITY GroupMasks[ANYSIZE_ARRAY];
    };
} CACHE_RELATIONSHIP, *PCACHE_RELATIONSHIP;

typedef struct _PROCESSOR_GROUP_INFO {
    BYTE MaximumProcessorCount;
    BYTE ActiveProcessorCount;
    BYTE Reserved[38];
    KAFFINITY ActiveProcessorMask;
} PROCESSOR_GROUP_INFO, *PPROCESSOR_GROUP_INFO;

typedef struct _GROUP_RELATIONSHIP {
    WORD MaximumGroupCount;
    WORD ActiveGroupCount;
    BYTE Reserved[20];
    PROCESSOR_GROUP_INFO GroupInfo[ANYSIZE_ARRAY];
} GROUP_RELATIONSHIP, *PGROUP_RELATIONSHIP;

typedef struct _SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX {
    LOGICAL_PROCESSOR_RELATIONSHIP Relationship;
    DWORD Size;
    union {
        PROCESSOR_RELATIONSHIP Processor;
        NUMA_NODE_RELATIONSHIP NumaNode;
        CACHE_RELATIONSHIP Cache;
        GROUP_RELATIONSHIP Group;
    };
} SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX, *PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX;

#endif /* MALFORGE_LOGICAL_PROCESSOR_TYPES_DEFINED */

WINBASEAPI BOOL WINAPI GetLogicalProcessorInformation(
    PSYSTEM_LOGICAL_PROCESSOR_INFORMATION Buffer, PDWORD ReturnedLength);
WINBASEAPI BOOL WINAPI GetLogicalProcessorInformationEx(
    LOGICAL_PROCESSOR_RELATIONSHIP RelationshipType,
    PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX Buffer, PDWORD ReturnedLength);

/* ------------------------------------------------------------------ */
/* Kernel / user APIs added after the legacy w32api snapshot           */
/* ------------------------------------------------------------------ */

WINBASEAPI ULONGLONG WINAPI GetTickCount64(VOID);
WINBASEAPI DWORD WINAPI GetThreadId(HANDLE Thread);
WINBASEAPI DWORD WINAPI GetProcessIdOfThread(HANDLE Thread);

#ifndef LIST_MODULES_DEFAULT
#define LIST_MODULES_DEFAULT 0x00
#endif
#ifndef LIST_MODULES_32BIT
#define LIST_MODULES_32BIT 0x01
#endif
#ifndef LIST_MODULES_64BIT
#define LIST_MODULES_64BIT 0x02
#endif
#ifndef LIST_MODULES_ALL
#define LIST_MODULES_ALL (LIST_MODULES_32BIT | LIST_MODULES_64BIT)
#endif

typedef BOOL (WINAPI *malforge_pEnumProcessModulesEx)(
    HANDLE hProcess, HMODULE *lphModule, DWORD cb, LPDWORD lpcbNeeded,
    DWORD dwFilterFlag);

static __inline BOOL malforge_EnumProcessModulesEx(
    HANDLE hProcess, HMODULE *lphModule, DWORD cb, LPDWORD lpcbNeeded,
    DWORD dwFilterFlag)
{
    static malforge_pEnumProcessModulesEx fn = NULL;
    static int tried = 0;

    if (!tried) {
        HMODULE hModule;
        tried = 1;
        hModule = LoadLibraryA("psapi.dll");
        if (hModule) {
            fn = (malforge_pEnumProcessModulesEx)
                (void *)GetProcAddress(hModule, "EnumProcessModulesEx");
        }
        if (!fn) {
            hModule = GetModuleHandleA("kernel32.dll");
            if (hModule) {
                fn = (malforge_pEnumProcessModulesEx)
                    (void *)GetProcAddress(hModule, "K32EnumProcessModulesEx");
            }
        }
    }
    if (fn) {
        return fn(hProcess, lphModule, cb, lpcbNeeded, dwFilterFlag);
    }
    /* Fall back to the legacy API when the Ex entry point is unavailable. */
    return EnumProcessModules(hProcess, lphModule, cb, lpcbNeeded);
}
#define EnumProcessModulesEx malforge_EnumProcessModulesEx

typedef BOOL (WINAPI *malforge_pGetThreadInformation)(
    HANDLE hThread, DWORD ThreadInformationClass, LPVOID ThreadInformation,
    DWORD ThreadInformationSize);

static __inline BOOL malforge_GetThreadInformation(
    HANDLE hThread, DWORD ThreadInformationClass, LPVOID ThreadInformation,
    DWORD ThreadInformationSize)
{
    static malforge_pGetThreadInformation fn = NULL;
    static int tried = 0;

    if (!tried) {
        HMODULE hModule;
        tried = 1;
        hModule = GetModuleHandleA("kernel32.dll");
        if (hModule) {
            fn = (malforge_pGetThreadInformation)
                (void *)GetProcAddress(hModule, "GetThreadInformation");
        }
        if (!fn) {
            hModule = GetModuleHandleA("kernelbase.dll");
            if (hModule) {
                fn = (malforge_pGetThreadInformation)
                    (void *)GetProcAddress(hModule, "GetThreadInformation");
            }
        }
    }
    if (!fn) {
        SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
        return FALSE;
    }
    return fn(hThread, ThreadInformationClass, ThreadInformation,
              ThreadInformationSize);
}

#ifndef MALFORGE_THREAD_INFORMATION_DEFINED
#define MALFORGE_THREAD_INFORMATION_DEFINED
typedef enum _THREAD_INFORMATION_CLASS {
    ThreadMemoryPriority = 0,
    ThreadAbsoluteCpuPriority,
    ThreadDynamicCodePolicy,
    ThreadPowerThrottling,
    ThreadInformationClassMax
} THREAD_INFORMATION_CLASS;

typedef struct _MEMORY_PRIORITY_INFORMATION {
    ULONG MemoryPriority;
} MEMORY_PRIORITY_INFORMATION, *PMEMORY_PRIORITY_INFORMATION;
#endif

#define GetThreadInformation malforge_GetThreadInformation

typedef BOOL (WINAPI *malforge_pClipboardListener)(HWND hWnd);

static __inline BOOL malforge_AddClipboardFormatListener(HWND hWnd)
{
    static malforge_pClipboardListener fn = NULL;
    static int tried = 0;

    if (!tried) {
        HMODULE hModule;
        tried = 1;
        hModule = GetModuleHandleA("user32.dll");
        if (hModule) {
            fn = (malforge_pClipboardListener)
                (void *)GetProcAddress(hModule, "AddClipboardFormatListener");
        }
    }
    if (!fn) {
        SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
        return FALSE;
    }
    return fn(hWnd);
}

static __inline BOOL malforge_RemoveClipboardFormatListener(HWND hWnd)
{
    static malforge_pClipboardListener fn = NULL;
    static int tried = 0;

    if (!tried) {
        HMODULE hModule;
        tried = 1;
        hModule = GetModuleHandleA("user32.dll");
        if (hModule) {
            fn = (malforge_pClipboardListener)
                (void *)GetProcAddress(hModule, "RemoveClipboardFormatListener");
        }
    }
    if (!fn) {
        SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
        return FALSE;
    }
    return fn(hWnd);
}

#define AddClipboardFormatListener malforge_AddClipboardFormatListener
#define RemoveClipboardFormatListener malforge_RemoveClipboardFormatListener

WINBASEAPI BOOL WINAPI EnumResourceTypesExA(
    HMODULE hModule, ENUMRESTYPEPROCA lpEnumFunc, LONG_PTR lParam,
    DWORD wLangId, DWORD dwFlags);

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#ifndef FILE_DIR_DISALLOWED
#define FILE_DIR_DISALLOWED 9
#endif

#ifndef SE_PRIVILEGE_REMOVED
#define SE_PRIVILEGE_REMOVED (0x00000004L)
#endif

#ifndef SidTypeLabel
#define SidTypeLabel ((SID_NAME_USE)10)
#endif

#ifndef PROCESSOR_ARCHITECTURE_ARM64
#define PROCESSOR_ARCHITECTURE_ARM64 12
#endif

#ifndef TH32CS_SNAPMODULE32
#define TH32CS_SNAPMODULE32 0x00000010
#endif

#ifndef NUMA_NO_PREFERRED_NODE
#define NUMA_NO_PREFERRED_NODE ((DWORD)-1)
#endif

#ifndef CONTEXT_ALL
#define CONTEXT_ALL (CONTEXT_CONTROL | CONTEXT_INTEGER | CONTEXT_SEGMENTS | \
                     CONTEXT_FLOATING_POINT | CONTEXT_DEBUG_REGISTERS)
#endif

#ifndef MALFORGE_MEM_EXTENDED_PARAMETER_DEFINED
#define MALFORGE_MEM_EXTENDED_PARAMETER_DEFINED
typedef struct DECLSPEC_ALIGN(8) _MEM_EXTENDED_PARAMETER {
    struct {
        DWORD64 Type : 8;
        DWORD64 Reserved : 56;
    };
    union {
        DWORD64 ULong64;
        PVOID Pointer;
        SIZE_T Size;
        HANDLE Handle;
        DWORD ULong;
    };
} MEM_EXTENDED_PARAMETER, *PMEM_EXTENDED_PARAMETER;
#endif

WINBASEAPI HANDLE WINAPI CreateRemoteThreadEx(
    HANDLE hProcess, LPSECURITY_ATTRIBUTES lpThreadAttributes,
    SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress,
    LPVOID lpParameter, DWORD dwCreationFlags, LPVOID lpAttributeList,
    LPDWORD lpThreadId);

WINBASEAPI BOOL WINAPI DecryptFileA(LPCSTR lpFileName, DWORD dwReserved);

WINBASEAPI LPVOID WINAPI VirtualAllocExNuma(
    HANDLE hProcess, LPVOID lpAddress, SIZE_T dwSize, DWORD flAllocationType,
    DWORD flProtect, DWORD nndPreferred);

WINBASEAPI BOOL WINAPI GetFileEncryptionStatusA(LPCSTR lpFileName, LPDWORD lpStatus);

/* ------------------------------------------------------------------ */
/* DPAPI / CryptoAPI additions                                         */
/* ------------------------------------------------------------------ */

#ifndef CRYPTPROTECT_AUDIT
#define CRYPTPROTECT_AUDIT 0x10
#endif

#ifndef CRYPT_STRING_BASE64
#define CRYPT_STRING_BASE64 0x00000001
#endif
#ifndef CRYPT_STRING_HEX
#define CRYPT_STRING_HEX 0x00000004
#endif
#ifndef CRYPT_STRING_HEXASCII
#define CRYPT_STRING_HEXASCII 0x00000005
#endif
#ifndef CRYPT_STRING_HEXRAW
#define CRYPT_STRING_HEXRAW 0x0000000c
#endif
#ifndef CRYPT_STRING_NOCRLF
#define CRYPT_STRING_NOCRLF 0x40000000
#endif

#ifndef CALG_SHA_256
#define ALG_SID_SHA_256 12
#define CALG_SHA_256 (ALG_CLASS_HASH | ALG_TYPE_ANY | ALG_SID_SHA_256)
#endif

typedef BOOL (WINAPI *malforge_pCryptBinaryToStringA)(
    const BYTE *pbBinary, DWORD cbBinary, DWORD dwFlags, LPSTR pszString,
    DWORD *pcchString);

static __inline BOOL malforge_CryptBinaryToStringA(
    const BYTE *pbBinary, DWORD cbBinary, DWORD dwFlags, LPSTR pszString,
    DWORD *pcchString)
{
    static malforge_pCryptBinaryToStringA fn = NULL;
    static int tried = 0;

    if (!tried) {
        HMODULE hModule;
        tried = 1;
        hModule = LoadLibraryA("crypt32.dll");
        if (hModule) {
            fn = (malforge_pCryptBinaryToStringA)
                (void *)GetProcAddress(hModule, "CryptBinaryToStringA");
        }
    }
    if (!fn) {
        SetLastError(ERROR_PROC_NOT_FOUND);
        return FALSE;
    }
    return fn(pbBinary, cbBinary, dwFlags, pszString, pcchString);
}
#define CryptBinaryToString malforge_CryptBinaryToStringA
#define CryptBinaryToStringA malforge_CryptBinaryToStringA

typedef BOOL (WINAPI *malforge_pCryptStringToBinaryA)(
    LPCSTR pszString, DWORD cchString, DWORD dwFlags, BYTE *pbBinary,
    DWORD *pcbBinary, DWORD *pdwSkip, DWORD *pdwFlags);

static __inline BOOL malforge_CryptStringToBinaryA(
    LPCSTR pszString, DWORD cchString, DWORD dwFlags, BYTE *pbBinary,
    DWORD *pcbBinary, DWORD *pdwSkip, DWORD *pdwFlags)
{
    static malforge_pCryptStringToBinaryA fn = NULL;
    static int tried = 0;

    if (!tried) {
        HMODULE hModule;
        tried = 1;
        hModule = LoadLibraryA("crypt32.dll");
        if (hModule) {
            fn = (malforge_pCryptStringToBinaryA)
                (void *)GetProcAddress(hModule, "CryptStringToBinaryA");
        }
    }
    if (!fn) {
        SetLastError(ERROR_PROC_NOT_FOUND);
        return FALSE;
    }
    return fn(pszString, cchString, dwFlags, pbBinary, pcbBinary, pdwSkip,
              pdwFlags);
}
#define CryptStringToBinary malforge_CryptStringToBinaryA
#define CryptStringToBinaryA malforge_CryptStringToBinaryA

/* ------------------------------------------------------------------ */
/* MSVC CRT secure-string helper (exported by msvcrt.dll)              */
/* ------------------------------------------------------------------ */

#ifndef MALFORGE_STRCPY_S_DECLARED
#define MALFORGE_STRCPY_S_DECLARED
int strcpy_s(char *dest, size_t destsz, const char *src);
int strcat_s(char *dest, size_t destsz, const char *src);
int wcscat_s(wchar_t *dest, size_t destsz, const wchar_t *src);
#endif

#endif /* MinGW.org */

#endif /* MALFORGE_MINGW_COMPAT_H */
