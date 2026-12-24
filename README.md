# MALFORGE

**Windows API Arsenal for Security Research & Malware Analysis**

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/Platform-Windows-0078D4?logo=windows)](https://www.microsoft.com/windows)
[![Language](https://img.shields.io/badge/Language-C-00599C?logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))

## What this is

MALFORGE is a collection of **57 standalone C console programs**, each one a
small, compilable demonstration of a Windows API that malware commonly uses.
The samples are grouped into six categories taken from the malware-analysis
taxonomy used by [MALAPI.io](https://malapi.io/) and
[MITRE ATT&CK](https://attack.mitre.org/):

- Anti-Debugging (12 samples)
- Enumeration (12 samples)
- Evasion (8 samples)
- Injection (12 samples)
- Ransomware (6 samples)
- Spying (7 samples)

Every `.c` file has its own `main()`, so the build produces 57 separate
executables rather than one library. Each sample does one focused thing,
prints what it observed, and exits; nothing is a complete tool or a deployable
payload.

## The problem it solves

When you read a malware analysis report or a MALAPI entry, you get a list of
API names ("the sample calls `VirtualAllocEx`, `WriteProcessMemory`,
`CreateRemoteThread`"). Translating that list into working C that compiles,
runs, and shows the expected behaviour is still manual work: you have to know
the headers, the link libraries, the calling conventions, and which calls need
elevation.

MALFORGE closes that gap. It gives you, for each technique:

- a minimal working C implementation of the API call pattern,
- the documentation for the APIs involved (per-category `README.md`, plus a
  consolidated API index in [`Index/README.md`](Index/README.md)),
- a build system and CI that prove all 57 samples compile on Windows.

It is useful for:

- **Malware analysts and reverse engineers** who want to reproduce a behaviour
  from a report in a lab to see what it looks like at runtime.
- **Detection engineers** who want a known-good sample of an API pattern to
  test logging, EDR rules, or Sysmon configuration against.
- **Students** learning Windows internals and security APIs from code they can
  read end to end.

## Requirements

- Windows 10 (1809+) or Windows 11
- One C toolchain:
  - Visual Studio 2019/2022 ("Desktop development with C++"), or
  - MinGW-w64 (MSYS2 or WinLibs)
- CMake 3.16 or newer (only if you use the CMake build)
- Administrator privileges for some samples (noted in their documentation)

## Build

### All 57 samples with CMake (recommended)

With Visual Studio:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel
# Output: build\bin\Release\*.exe
```

With MinGW-w64:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --parallel
# Output: build\bin\*.exe
```

Verify the count:

```powershell
(Get-ChildItem build\bin -Recurse -Filter *.exe).Count   # 57
```

Legacy MinGW.org (GCC 6.3) is supported automatically: `CMakeLists.txt`
force-includes `compat/mingw_compat.h`, which supplies headers and declarations
that the old w32api is missing. `compat/winternl.h` and `compat/icmpapi.h` are
part of the same compatibility layer.

### A single sample without CMake

```powershell
gcc "Enumeration/Process Enumeration/ProcessEnumeration.c" -o ProcessEnumeration.exe -lpsapi -lkernel32
```

The full list of system libraries linked by CMake is in `CMakeLists.txt`; the
per-module READMEs name the libraries each sample needs.

### CI

`.github/workflows/build.yml` builds every push and pull request on
`windows-latest` with MSVC and fails if the build does not produce exactly 57
executables in `build/bin`.

## Run and test

The samples are demonstrations, not toys: run them only inside a disposable
Windows VM (VMware, VirtualBox, Hyper-V) with a snapshot taken first.

- **[RUNNING.md](RUNNING.md)** lists all 57 programs: what each one does, what
  to type or press, and which files it creates.
- `scripts/smoke-test.ps1` runs the **31 non-interactive** samples, gives each
  30 seconds, and prints a PASS/TIMEOUT/CRASH table. Logs go to
  `%TEMP%\malforge_smoke_<id>\logs\`.

```powershell
powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1
# or point at a build folder explicitly:
powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1 -BuildDir build\bin\Release
```

The other 26 samples wait for a key press, show a menu, or install a hotkey or
hook; run those by hand following RUNNING.md.

## What is in each category

| Category | Samples | What the samples demonstrate |
|---|---|---|
| [Anti-Debugging](Anti-Debugging/README.md) | 12 | Debugger detection through PEB flags (`IsDebuggerPresent`, `NtQueryInformationProcess`), `OutputDebugStringA`, `Sleep` timing, window and process scans for analysis tools, CPU-topology and hostname heuristics, clipboard-format checks, timing checks, and a read-only `SeShutdownPrivilege` probe. |
| [Enumeration](Enumeration/README.md) | 12 | File system, registry, process, thread, module, driver, network resource, user account, window, locale/time, resource, and system information enumeration. |
| [Evasion](Evasion/README.md) | 8 | DPAPI data protection, dynamic code loading, process-scoped environment manipulation, file timestamp and mapping manipulation, suspended process creation with remote `LoadLibrary`, time-based sandbox detection, token privilege handling, and UI-based evasion with global hotkeys. |
| [Injection](Injection/README.md) | 12 | APC injection, classic DLL injection, DLL loading and module management, heap manipulation, memory copy and memory manipulation (including `VirtualAllocEx`, `VirtualProtectEx`, `VirtualAlloc2`), handle duplication, process manipulation (hollowing building blocks), section mapping, specialized techniques, synchronization, and token manipulation. |
| [Ransomware](Ransomware/README.md) | 6 | Cryptographic building blocks only: CryptoAPI context management, DPAPI, Base64/hex encoding, high-level file encryption (EFS), hashing (MD5/SHA-1/SHA-256), and key generation/derivation. |
| [Spying](Spying/README.md) | 7 | Clipboard surveillance, raw input device registration, keystroke capture APIs, window message interception, screen capture, window/focus tracking, and low-level keyboard/mouse hooks. |

`Index/README.md` contains the full API index with a one-line explanation for
each API, and the deck
`Index/MALFORGE_Windows_API_Arsenal_for_Security_Research_&_Malware_Analysis (1).pptx`
is the companion presentation.

## Design notes

- **Each sample owns its process.** Injection and process samples start a
  suspended `notepad.exe` that they create themselves and terminate before
  exit. No sample targets a process you did not start.
- **No destructive operations.** The shutdown sample checks for
  `SeShutdownPrivilege` instead of calling `ExitWindowsEx`; the token
  escalation sample enables nothing; the file encryption sample works on one
  temporary file it creates.
- **No files shipped as payloads.** `Dynamic_Code_Loading.c` looks for an
  embedded `RT_RCDATA` resource with ID 101; the repository intentionally does
  not ship one, so the sample reports "not found" until you add your own (the
  steps are in RUNNING.md, section 7).
- **Portable C11.** Builds with MSVC (`/W3`) and MinGW-w64 (`-Wall`), on one
  codebase without per-compiler source forks.

## References

- [MALAPI.io](https://malapi.io/) - Windows API reference organized by malware behaviour.
- [MITRE ATT&CK](https://attack.mitre.org/) - adversarial tactics and techniques.
- [Microsoft Windows API documentation](https://learn.microsoft.com/en-us/windows/win32/api/)
- [Windows Internals, Part 1](https://www.microsoftpressstore.com/store/windows-internals-part-1-9780735684188) (Russinovich, Solomon, Ionescu)
- [LOLBAS](https://lolbas-project.github.io/) - Living Off The Land Binaries and Scripts.

## Errors and changes

See [CHANGELOG.md](CHANGELOG.md) for the build system, CI, and correctness
fixes applied to the samples.

## Contributing

1. Fork the repository and create a feature branch.
2. Keep each sample standalone, with its own `main()`, and matching the C11 /
   MSVC+MinGW constraints above.
3. Document the APIs in the category README and `Index/README.md`.
4. Update RUNNING.md if the sample needs input or creates files.
5. Make sure the CMake build still produces 57 executables (58 if you added a
   sample, and update the CI check and this README to match).
6. Open a pull request describing the change.

## Legal and safety

These samples demonstrate APIs that are also used by malware. Use them only on
systems you own or are explicitly authorized to test, in an isolated lab
environment. Users are responsible for complying with applicable law and for
obtaining authorization before running any sample.

**The code samples are provided "AS IS", without warranty of any kind.** The
authors and contributors are not responsible for any misuse, damage, or legal
consequences resulting from the use of these code samples.

## License

MIT. See [LICENSE](LICENSE).

## Contact

Open an issue for questions, discussions, or responsible disclosure, or email
[vasandilaksan@gmail.com](mailto:vasandilaksan@gmail.com).
