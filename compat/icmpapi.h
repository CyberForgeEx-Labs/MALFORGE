/*
 * <icmpapi.h> fallback for MinGW.org, whose w32api does not ship it.
 * On toolchains that have the real header this wrapper forwards to it.
 */
#ifndef MALFORGE_ICMPAPI_WRAPPER_H
#define MALFORGE_ICMPAPI_WRAPPER_H

#include "mingw_compat.h"
#ifdef MALFORGE_LEGACY_MINGW

#include <windows.h>
#include <ipexport.h>

typedef HANDLE (WINAPI *malforge_pIcmpCreateFile)(VOID);
typedef BOOL (WINAPI *malforge_pIcmpCloseHandle)(HANDLE);
typedef DWORD (WINAPI *malforge_pIcmpSendEcho)(HANDLE, IPAddr, LPVOID, WORD,
                                               PIP_OPTION_INFORMATION, LPVOID,
                                               DWORD, DWORD);

static __inline HMODULE malforge_icmp_module(void)
{
    HMODULE h = LoadLibraryA("iphlpapi.dll");
    if (!h) {
        h = LoadLibraryA("icmp.dll");
    }
    return h;
}

static __inline HANDLE WINAPI malforge_IcmpCreateFile(VOID)
{
    static malforge_pIcmpCreateFile fn = NULL;
    static int tried = 0;
    if (!tried) {
        HMODULE h;
        tried = 1;
        h = malforge_icmp_module();
        if (h) {
            fn = (malforge_pIcmpCreateFile)
                (void *)GetProcAddress(h, "IcmpCreateFile");
        }
    }
    if (!fn) {
        SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
        return INVALID_HANDLE_VALUE;
    }
    return fn();
}

static __inline BOOL WINAPI malforge_IcmpCloseHandle(HANDLE hIcmp)
{
    static malforge_pIcmpCloseHandle fn = NULL;
    static int tried = 0;
    if (!tried) {
        HMODULE h;
        tried = 1;
        h = malforge_icmp_module();
        if (h) {
            fn = (malforge_pIcmpCloseHandle)
                (void *)GetProcAddress(h, "IcmpCloseHandle");
        }
    }
    if (!fn) {
        SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
        return FALSE;
    }
    return fn(hIcmp);
}

static __inline DWORD WINAPI malforge_IcmpSendEcho(
    HANDLE hIcmp, IPAddr dest, LPVOID requestData, WORD requestSize,
    PIP_OPTION_INFORMATION requestOptions, LPVOID replyBuffer,
    DWORD replySize, DWORD timeout)
{
    static malforge_pIcmpSendEcho fn = NULL;
    static int tried = 0;
    if (!tried) {
        HMODULE h;
        tried = 1;
        h = malforge_icmp_module();
        if (h) {
            fn = (malforge_pIcmpSendEcho)
                (void *)GetProcAddress(h, "IcmpSendEcho");
        }
    }
    if (!fn) {
        SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
        return 0;
    }
    return fn(hIcmp, dest, requestData, requestSize, requestOptions,
              replyBuffer, replySize, timeout);
}

#define IcmpCreateFile malforge_IcmpCreateFile
#define IcmpCloseHandle malforge_IcmpCloseHandle
#define IcmpSendEcho malforge_IcmpSendEcho

#else

#include_next <icmpapi.h>

#endif /* MALFORGE_LEGACY_MINGW */

#endif /* MALFORGE_ICMPAPI_WRAPPER_H */
