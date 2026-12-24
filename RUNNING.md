# MALFORGE — How to Build and Run the 57 Samples (Plain-English Guide)

This guide explains — in very simple words — what the 57 programs are, how to
"bake" (build) them, and how to test every one of them.

---

## 1. The big picture (the 5-year-old version)

Think of every `.c` file as a **recipe** written in C.

- A **compiler** is the **oven**. It turns a recipe into an **`.exe`** (a little
  program you can run — the **cake**).
- Each of the 57 `.c` files has its own `main()`, so each one becomes its own
  **separate `.exe`**. That's why you get 57 programs, not one.
- When you run an `.exe` in a black console window, you see text. Some programs
  wait for you to press **Enter** before they close. Some have a **menu**.
  A few install **keyboard hooks or global hotkeys**, so they keep running
  until you press their special stop key.

**One rule first:** these samples demonstrate security-sensitive Windows APIs
(debugging checks, process injection, hooks, encryption). Run them inside a
**throw-away Windows VM** (VMware / VirtualBox / Hyper-V) with a **snapshot**
taken first. Never on your everyday machine.

---

## 2. Step 1 — Install the "oven" (once)

You need **one** of these toolchains:

| Toolchain | What to install |
|---|---|
| MSVC (Visual Studio) | Visual Studio 2022 → "Desktop development with C++" workload |
| MinGW-w64 | MSYS2 or WinLibs GCC (add `gcc.exe` and `mingw32-make.exe` to PATH) |

And **CMake** (version 3.16+): check with `cmake --version`.

---

## 3. Step 2 — Build all 57 programs (one time)

Open **PowerShell** in the repository root (`F:\Repositories\MALFORGE`) and
choose one:

**A. With Visual Studio (MSVC):**

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel
```

**B. With MinGW-w64:**

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --parallel
```

**What you should see:** the build finishes without errors, and CMake prints
lines like `malforge_13_File_SysEnum.vcxproj -> ...\build\bin\Release\File_SysEnum.exe`.

**Where are the `.exe` files?**

- MSVC: `build\bin\Release\`
- MinGW: `build\bin\`

Count them:

```powershell
(Get-ChildItem build\bin -Recurse -Filter *.exe).Count   # must print 57
```

> The build system is `CMakeLists.txt` at the repo root. It finds every `.c`
> file (ignoring the `build` folder) and makes one `.exe` per file.
> Every `.c` is also compiled by the CI workflow `.github/workflows/build.yml`
> on every push, so a green check means all 57 build on MSVC.

---

## 4. Step 3 — Run one program (the "taste test")

```powershell
cd build\bin\Release        # or build\bin for MinGW
.\IsDebuggerPresent.exe
```

You'll see text like:

```
Result -> No debugger detected. [OK]
```

> **Tip:** don't double-click the `.exe` from Explorer — the window closes
> instantly and you can't read it. Always start it from PowerShell so the text
> stays on screen ("Press Enter to exit...").

**What each program "needs" from you:**

| Kind | How to spot it | What you do |
|---|---|---|
| Just runs | Prints results and ends | Do nothing |
| Enter at the end | Prints `Press Enter to exit...` | Press **Enter** |
| Enter between steps | Prints `Press Enter to continue...` | Press **Enter** several times (count below) |
| Menu | Prints numbered choices, `Choice:` | Type a number, press Enter |
| Hotkey / hook | Prints "try pressing Ctrl+Alt+..." | Press the listed keys; use its stop key |

---

## 5. Step 4 — Test all 57

### 5a. The easy 31 (automatic smoke test)

`scripts/smoke-test.ps1` runs every sample that needs **no keyboard input**,
gives each 30 seconds, captures a log, and prints a PASS/TIMEOUT table:

```powershell
# after building (see Step 2)
powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1
# or point at a custom folder:
powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1 -BuildDir build\bin\Release
```

Expected: `OK 31`, `TIMEOUT 0`, `CRASH 0`. Logs are saved under
`%TEMP%\malforge_smoke_<id>\logs\`.

### 5b. The interactive 26 (click-through)

For these, read the "Press / do this" column below and watch the console.

---

## 6. All 57 programs, one by one

### Anti-Debugging (12) — "am I being watched?"

| # | EXE | What it does (simple) | Press / do this |
|---|---|---|---|
| 1 | `OutputDebugStringA` | Asks Windows to pass a message to a debugger; checks last-error + `IsDebuggerPresent` as a cross-check | Nothing — ends |
| 2 | `Sleep_SleepEx` | Sleeps briefly several times and measures the time to spot breakpoint delays | Nothing — ends |
| 3 | `IsDebuggerPresent` | Asks the process environment block "is a debugger attached?" | Nothing — ends |
| 4 | `NtQueryInformationProcess` | Low-level version of the same question via `ntdll` | Nothing — ends |
| 5 | `GetLogicalProcessorInformation` | Counts CPU cores / caches as a virtual-machine hint | Nothing — ends |
| 6 | `GetUserNameA___GetComputerNameA` | Reads user/computer names and checks sandbox-style names | Nothing — ends |
| 7 | `CreateToolhelp32Snapshot` | Lists running processes looking for debuggers/analyzers (x64dbg, Procmon, …) | Nothing — ends |
| 8 | `FindWindowA` | Looks for debugger/tool windows by title/class | Nothing — ends |
| 9 | `CountClipboardFormats` | Counts clipboard formats (a tiny sandbox fingerprint) | Nothing — ends |
| 10 | `ExitWindowsEx` | **Read-only** checks whether your token holds shutdown privilege — it does **not** shut down anything | Nothing — ends |
| 11 | `GetTickCount_GetTickCount64` | Measures elapsed time around work to spot stepping | Nothing — ends |
| 12 | `QueryPerformanceCounter` | High-resolution timing check | Nothing — ends |

### Enumeration (12) — "what is on this machine?"

| # | EXE | What it does (simple) | Press / do this |
|---|---|---|---|
| 13 | `File_SysEnum` | Finds files, Windows/system folders, checks a path, lists drives | **Enter** at the end |
| 14 | `LocalTimeEnumeration` | Prints local/system time and locale information | Nothing — ends |
| 15 | `Memory_File_Attribute` | Reads own memory, reads a file, queries memory regions, checks attributes | Optional argument: a file path (`.\Memory_File_Attribute.exe C:\Windows\win.ini`). No argument = makes/uses `%TEMP%\test_readfile.txt` |
| 16 | `Module_DriverEnum` | Lists kernel drivers and loaded modules (with bases/sizes) | Nothing — ends |
| 17 | `NetworkResourceEnumeration` | Enumerates shares/sessions/protocols and network adapters; the "connect to a share" step is print-only (does not touch your drive map) | **Enter** at the end |
| 18 | `ProcessEnumeration` | Lists processes and shows memory, CPU times, priority, exit codes | Nothing — ends |
| 19 | `RegistryEnumeration` | Read-only walk of a few registry keys (HKLM\SOFTWARE\Microsoft, HKCU\Software, …) | **Enter** at the end |
| 20 | `ResourceEnumeration` | Lists resources (icons, dialogs, …) inside a DLL/EXE and IE cache entries | Optional argument: module path — default is `kernel32.dll`. **Enter** at the end |
| 21 | `SystemInfoEnumeration` | CPU topology (incl. `GetLogicalProcessorInformationEx`), native system info, language, versions, WoW64, drive types | **Enter** at the end |
| 22 | `ThreadEnumeration` | Lists threads; calls `GetThreadInformation` (memory priority) and `GetThreadPriority` | Nothing — ends |
| 23 | `UserAccountEnumeration` | User/computer name, account/SID lookup, privileges | Nothing — ends |
| 24 | `WindowDesktopEnum` | Lists top-level windows with titles/classes/PIDs; desktop windows | **Enter** at the end |

### Evasion (8) — "hide / change the environment"

| # | EXE | What it does (simple) | Press / do this |
|---|---|---|---|
| 25 | `Data_Protection_OBF` | Protects and unprotects data with DPAPI; shows UUID conversion | Nothing — ends |
| 26 | `Dynamic_Code_Loading` | Loads a resource (type `RT_RCDATA`, ID `101`) from its own `.exe` into memory | Nothing — ends; with no resource it prints "not found". To add one, see §7 |
| 27 | `Environment_Manipulation` | Reads and temporarily sets environment variables and locale strings — **only inside its own process** | Nothing — ends |
| 28 | `File_System_manipulation` | Creates `test_file.txt` and `mapped_file.dat` in the current folder, changes timestamps, creates a file mapping, then deletes them | Nothing — ends. Run it from an empty scratch folder |
| 29 | `Process_Creation_Injection` | Starts `notepad.exe` suspended, writes a DLL path, calls `LoadLibraryW` in a remote thread, resumes, then kills the notepad | Argument: DLL path. No argument = placeholder `DLL_NAME` (injection reports failure, notepad is still cleaned up) |
| 30 | `Time_Based_Sandbox_Detection` | Native sleep, waitable timer, timer queue, `SetTimer`, `select`, loopback ICMP echo, `timeGetTime` | **Enter** at the end |
| 31 | `Token_Manipulation_Escalation` | Prints token/user/SID info; tries to enable privileges it already holds (no escalation) | **Enter** at the end |
| 32 | `UI_Based_Evasion_APIs` | Opens a window and registers global hotkeys | Press **Ctrl+Alt+E** to exit, **Ctrl+Alt+H** for a help box, **Win+F9** for a custom action |

### Injection (12) — "make another process run code"

> Everything here targets processes **you own** (usually `notepad.exe` that the
> sample starts itself and kills at the end). Run as a normal user; no admin
> is needed unless you inject into an elevated process.

| # | EXE | What it does (simple) | Press / do this |
|---|---|---|---|
| 33 | `APC_Injection_Demonstration` | Creates its own thread that waits, then queues APC callbacks to it (4 API variants + `OpenThread`) | **Enter** at the end |
| 34 | `Classic_DLL_Injection` | Demonstrates `LoadLibrary`, `GetProcAddress`, `OpenThread`; with arguments injects a DLL into another process via `CreateRemoteThread`, `CreateRemoteThreadEx`, `NtCreateThreadEx` | Arguments: `<process_name> <dll_path>`, e.g. `.\Classic_DLL_Injection.exe notepad.exe C:\Temp\mydll.dll`. No arguments = API demos only, ends by itself |
| 35 | `DLL_Loading_module_management` | `LoadLibrary`/`LoadLibraryExA` flags, `LdrLoadDll`, `GetModuleHandleA`, `EnumProcessModules` | **Enter** at the end |
| 36 | `Heap_Manipulation` | Private heaps: `HeapCreate`, `HeapAlloc`, `HeapReAlloc`, `GetProcessHeap`, `GetProcessHeaps`, `RtlCreateHeap`, legacy `GlobalAlloc` | Optional argument `1`–`7` runs one demo (`.\Heap_Manipulation.exe 3`). **Enter** at the end |
| 37 | `Memory_Copy_Operations` | `RtlMoveMemory`, `RtlCopyMemory`; starts suspended notepad, writes/reads memory, ends it | Nothing — ends |
| 38 | `Memory_Manipulation` | `VirtualAlloc`/`VirtualAllocEx`, `VirtualProtect`/`Ex`, `VirtualAllocExNuma`, `ReadProcessMemory`, native `Nt*` memory calls, `VirtualAlloc2`; each remote demo uses a suspended notepad and kills it | **Enter** at the end |
| 39 | `Object_Duplication_handles` | Duplicates an event, a mutex (into a child process), and a file handle; verifies the duplicate works | **Enter** at the end |
| 40 | `Process_Manipulation_Demonstration` | Suspended process creation, `Get/SetThreadContext`, suspend/resume, `VirtualAllocEx`, `WriteProcessMemory` read-back, native `NtResumeThread`/`NtSuspendProcess` — the building blocks of hollowing (no actual hollowing) | Nothing — ends (terminates its notepad instances) |
| 41 | `Section_Mapping` | File-mapping APIs (`CreateFileMappingA`, `MapViewOfFile*`, `NtCreateSection`, `NtMapViewOfSection`) | No arguments = demos only. Arguments: `<process_name> <dll_path>` maps raw DLL bytes into that process (does **not** execute them; needs a loader) — ends |
| 42 | `Specialized_Techniques` | Atom/property demo, DEP policy call, locale-callback shellcode, UUID conversion, debug API, `LocalAlloc` shellcode, `Toolhelp32ReadProcessMemory` scan | **A MessageBox pops up** ("Vasan Inject" / "Success!") — click **OK**. **Enter** at the end |
| 43 | `Synchronization_waiting_operations` | Event/thread waits, alertable waits, native `NtWaitFor*`, starts notepad and waits | Press **Enter** mid-run when it says "Press Enter to terminate..." (it ends the notepad), then finishes |
| 44 | `Token_Manipulation` | Read-only token/privilege queries (who am I, groups, integrity, SeDebugPrivilege status) | **Enter** at the end |

### Ransomware (6) — cryptography building blocks (demo only, no files harmed)

| # | EXE | What it does (simple) | Press / do this |
|---|---|---|---|
| 45 | `Crypto_Context` | Acquires a CryptoAPI context, hashes, derives an AES key, encrypts/decrypts a small buffer | Nothing — ends |
| 46 | `Data_Protection` | DPAPI protect/unprotect with optional entropy, scope and flags | Nothing — ends |
| 47 | `Encoding_Decoding` | Base64 and hex encode/decode with `CryptBinaryToString`/`CryptStringToBinary` | **Enter** at the end |
| 48 | `File_Encryption` | Creates `encrypted_test.txt`, tries EFS `EncryptFileA` (fails if EFS is off), decrypts, deletes the file | Nothing — ends. May leave `encrypted_test.txt` if deletion fails |
| 49 | `Hashing_Operations` | MD5/SHA-1/SHA-256 hashing and hex output | **Enter** at the end |
| 50 | `Key_generate_deriviate` | `CryptGenRandom`, `CryptDeriveKey` from a password, key parameters, encrypt/decrypt | Nothing — ends |

### Spying (7) — keyboard, clipboard, windows, screens

| # | EXE | What it does (simple) | Press / do this |
|---|---|---|---|
| 51 | `Get_Clipboard_Data` | Reads current clipboard text/formats, or watches it live | Menu: **1** = read once, **2** = live monitor (stop with **Ctrl+C**), **3** = exit |
| 52 | `Input_Device_Registration` | Registers raw keyboard/mouse input and global hotkeys | Move mouse / type; **Ctrl+Alt+K** = stats, **Ctrl+Shift+M** = reset counters. Exit with **Ctrl+C** or close the console window |
| 53 | `Keystroke_Capture` | Six keyboard-API demos (async state, keyboard state, key name, scan codes) | Menu **0**–**6**; each runs briefly then returns to the prompt |
| 54 | `Message_Interception` | Window message demos: `GetMessage`, `PeekMessage`, post vs send, thread messages, timeouts, notifications | Press **Enter** 8 times to advance between demos, once more to exit |
| 55 | `Visual_Surveillance` | Screen capture via `BitBlt`, `PrintWindow`, `StretchBlt`; saves `.bmp` files | Menu **1**–**7** (**7** = exit). BMPs are written to the current folder |
| 56 | `Windows_Focus_Tracking` | Foreground window, attach thread input, focus-change polling, monitor one window | Press **Enter** after each of the 4 demos, then **Enter** to exit |
| 57 | `Window_Hooking` | Installs system-wide low-level keyboard (`WH_KEYBOARD_LL`) and mouse hooks; logs to `hook_monitor.log` | Type/move the mouse; stop with **Ctrl+Alt+S** or **Enter** in the console. **Enter** at the end |

---

## 7. Optional: giving `Dynamic_Code_Loading.exe` a resource

The sample looks for a resource called type `RT_RCDATA`, ID `101`. The repo no
longer ships one. To make one (in the folder that holds the `.c` file):

```powershell
# 1. put any small file next to the source (e.g. payload.bin)
Set-Content -Path payload.bin -Value "demo" -Encoding Byte
# 2. resource script
Set-Content -Path resources.rc -Value '101 RCDATA "payload.bin"'
# 3. compile the resource and link with the sample (MSVC)
rc.exe resources.rc
cl.exe Dynamic_Code_Loading.c resources.res
# or MinGW
windres resources.rc -O coff -o resources.res
gcc Dynamic_Code_Loading.c resources.res -o Dynamic_Code_Loading.exe
```

---

## 8. Files the tests create (all inside the current folder unless noted)

| Program | Creates | Removed afterwards? |
|---|---|---|
| `File_System_manipulation` | `test_file.txt`, `mapped_file.dat` | Yes |
| `File_Encryption` | `encrypted_test.txt` | Tried at the end |
| `Memory_File_Attribute` | `%TEMP%\test_readfile.txt` | Yes (when no argument is given) |
| `Object_Duplication_handles` | `test_handle.tmp` | Auto (delete-on-close) |
| `Visual_Surveillance` | `Fullscreen_*.bmp`, `Window_*.bmp`, `Scaled_*.bmp`, `Advanced_*.bmp`, `Bitblt_*.bmp` | No — delete manually |
| `Window_Hooking` | `hook_monitor.log` | No — delete manually |
| Every other sample | Nothing | — |

Running the smoke script uses a temporary folder (`%TEMP%\malforge_smoke_*`),
so the repository stays clean.

---

## 9. Troubleshooting

| Symptom | Fix |
|---|---|
| `cmake` / `gcc` not recognised | Open a new terminal after installing, or add the toolchain `bin` folder to PATH |
| `cmake -A x64` fails on old CMake | Use `cmake -S . -B build -G "Visual Studio 17 2022" -A x64`, or use the MinGW command |
| Window flashes and closes | Run from PowerShell (see §4). Programs that end without "Press Enter" finish immediately |
| Text looks like `[+]` boxes or strange symbols | The console font; harmless. `Memory_File_Attribute` tries to enable colour (ANSI) support |
| A sample prints "requires Administrator" / "access denied" | Open PowerShell **as Administrator** and run it again |
| Hotkey sample seems stuck | It waits for its stop key: **Ctrl+Alt+E** (UI_Based), **Ctrl+Alt+S** (Window_Hooking), **3** (Clipboard menu), **7** (Screen menu), or **Ctrl+C** |
| Antivirus / SmartScreen blocks an `.exe` | Expected: the samples are named like malware APIs. Use a lab VM and allow locally; the CI machine only builds them |
| Only 56 `.exe` files after building? | Build failed for one target — read the last error. `scripts/smoke-test.ps1` prints which `.exe` are missing |
| Using legacy MinGW.org (GCC 6.3 from `C:\MinGW`)? | Supported automatically: `CMakeLists.txt` force-includes `compat/mingw_compat.h`, which fills in the missing headers/declarations (no manual flags needed) |
| I need a single program quickly | `gcc "path\to\sample.c" -o sample.exe -lpsapi -lkernel32` (add other `-l` libs as listed in `CMakeLists.txt`), or just use the CMake target: `cmake --build build --target malforge_1_OutputDebugStringA` |

---

## 10. Cheat sheet

```powershell
# 1. Build all 57 (MSVC)
cmake -S . -B build -A x64
cmake --build build --config Release --parallel

# 2. Test the 31 non-interactive ones
powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1 -BuildDir build\bin\Release

# 3. Try a manual one
.\build\bin\Release\IsDebuggerPresent.exe
.\build\bin\Release\Heap_Manipulation.exe 3
.\build\bin\Release\Specialized_Techniques.exe    # click OK on the box, then Enter
```

That's it: **57 recipes → 57 cakes → test 31 automatically + 26 by hand.**
