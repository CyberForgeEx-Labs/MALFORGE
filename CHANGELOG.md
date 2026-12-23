# Changelog

All notable changes to MALFORGE are documented in this file.

## [Unreleased] - 2026-12-23

Comprehensive code review fixes, documentation alignment, and build infrastructure.

### Build system and CI

- Added `CMakeLists.txt` building one executable per sample (57 targets) with MSVC or MinGW-w64.
- Added `.github/workflows/build.yml` to build on `windows-latest` and assert 57 executables are produced.
- Removed the placeholder `resources.rc` that referenced a non-existent `mal.pdf`.

### Fixed build breakers

- `Enumeration/File System Enumeration/File_SysEnum.c`: renamed demo helpers (`Demo_*`) that collided with SDK ANSI macro prototypes (`GetWindowsDirectory`, `GetSystemDirectory`, `PathFileExists`).
- Added missing `<winternl.h>` includes (`Classic_DLL_Injection.c`, `DLL_Loading_module_management.c`, `Section_Mapping.c`, `Synchronization_waiting_operations.c`).
- `Data_Protection_OBF.c`: use `<wincrypt.h>` instead of mingw-only `<dpapi.h>`.
- `Section_Mapping.c`: use SDK `OBJECT_ATTRIBUTES`/`InitializeObjectAttributes` instead of redefining them.
- Guarded `STATUS_SUCCESS`/`STATUS_TIMEOUT` redefinitions; removed duplicate `UNICODE_STRING` typedef.

### Fixed correctness bugs

- `Specialized_Techniques.c`: corrected shellcode address patch offset (26, not 40), rebuilt payload with RIP-relative strings, resolved atom via `GlobalGetAtomNameA`, zero-padded UUID blocks and freed allocations, read target module base before `Toolhelp32ReadProcessMemory`.
- `Classic_DLL_Injection.c`: timeout no longer treated as success; remote buffer only freed after thread completion; checked remote `LoadLibrary` exit code; supplied missing printf argument.
- `OutputDebugStringA.c`: unchanged last-error is now reported as inconclusive and cross-checked with `IsDebuggerPresent`/`CheckRemoteDebuggerPresent`.
- `Token_Manipulation.c`: `Demo_AdjustTokenPrivileges` is now genuinely read-only (`GetTokenInformation`), no longer enabling `SeDebugPrivilege`.
- `ExitWindowsEx.c`: replaced destructive `ExitWindowsEx` shutdown/reboot/logoff calls with a read-only `SeShutdownPrivilege` token probe.
- `Visual_Surveillance.c`: snapshot bitmap with `CopyImage` before `GetDIBits`; check allocation and API returns.
- `Window_Hooking.c`: correct `GET_X_LPARAM`/`GET_Y_LPARAM`, `va_copy` for log file, non-blocking console stop.
- `Encoding_Decoding.c`: terminated/bounded string prints.
- `File_Encryption.c`: compare `FileEncryptionStatusA` constants instead of masking zero.
- `UI_Based_Evasion_APIs.c`: use `lstrlenA` for `TextOutA` lengths.
- `Heap_Manipulation.c`: `GlobalLock` before reading moveable realloc, correct `RtlDestroyHeap` type, LFH/segment heap labels, free original on realloc failure.
- `Memory_Manipulation.c`: resolve `VirtualAlloc2` from `kernelbase.dll`; decode `PAGE_*` with equality.
- `Section_Mapping.c`: resolve `MapViewOfFileNuma2` (with correct 8-arg signature) instead of non-exported `MapViewOfFile2`; report raw mapping honestly; unmap local view; `NtUnmapViewOfSection` declared/resolved.
- `Process_Manipulation_Demonstration.c`: pass writable command-line buffers to `CreateProcessA`.
- `Process_Creation_Injection.c`: check remote `LoadLibraryW` exit code, accept DLL path argument, terminate spawned process on cleanup.
- `Enumeration` fixes: `EnumDeviceDrivers` two-call size probe, `%p` format, module-name guards; `WNetEnumResource` buffer reset, offline `WNetAddConnection2A`, `GetAdaptersInfo` error handling; `Reg\Query`/`ResourceEnum` error caching and path conversion checks; CPU times via `ULARGE_INTEGER`; `GetFileSize`/`malloc` validation and full protection decode; `GetLogicalProcessorInformation` size/malloc checks; `GetThreadInformation` actually called; `SystemInfo` `%IX` portability; `WindowDesktop` malloc check.
- `Interception`/`Keystroke`/`Focus`/`RawInput`/`Clipboard`: WPARAM/LPARAM casts, real `GetKeyboardState` call, `scanf` validation, EOF-safe input drains, uninitialised buffer guards, `GetRawInputData` size validation.
- `Time_Based_Sandbox_Detection.c`: `GetModuleHandle` for ntdll, checked ICMP results on loopback.
- `Token_Manipulation_Escalation.c`: close source process handle on token open.
- `Crypto_Context.c`: `CRYPT_VERIFYCONTEXT` for symmetric-only demo.
- Misc: `<ctype.h>` includes, `%lu`/`%llu` casts, `SystemTimeToFileTime` check, APC parameter cast, `NtQueryInformationProcess` debug flags print.

### Documentation

- `README.md`: CMake quick start, removed non-existent `ProcessHollowing.exe` example, adjusted code-quality wording, added Option 1/2 build instructions.
- `Index/README.md`: removed APIs not implemented (`CheckRemoteDebuggerPresent` standalone, `NtReadVirtualMemoryEx`); corrected several one-liners.
- `Injection/README.md`: describe actual implemented techniques; removed reflective loading/manual mapping/heap spray/ALPC/extra-window-memory claims.
- `Injection/Specialized Techniques/README.md`: fixed compile commands (`Specialized_Techniques.c`, `psapi.lib`).
- `Evasion/Dynamic Code Loading & Execution/README.md`: point at `Dynamic_Code_Loading.c` and drop removed `resources.rc` link.
- `Anti-Debugging/System State Detection/README.md`: document non-destructive shutdown probe.
- `Anti-Debugging/Direct Debugger Detection/README.md`: clarify `CheckRemoteDebuggerPresent` usage.

### Verification

- Syntax check: 57/57 C sources with `gcc -fsyntax-only -Wall` (MinGW-w64 GCC 16.2, WinLibs).
- Full build: CMake + MinGW-w64 built 57/57 executables.
- MSVC not available in this environment; CI workflow covers it on `windows-latest`.
