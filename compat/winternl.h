/*
 * <winternl.h> fallback for MinGW.org, whose w32api does not ship it.
 * On MinGW-w64 and other toolchains with the real header this wrapper simply
 * forwards to the system header via #include_next.
 */
#ifndef MALFORGE_WINTERNL_WRAPPER_H
#define MALFORGE_WINTERNL_WRAPPER_H

#include "mingw_compat.h"
#if defined(MALFORGE_LEGACY_MINGW)
/* handled above */
#else
#include_next <winternl.h>
#endif

#endif /* MALFORGE_WINTERNL_WRAPPER_H */
