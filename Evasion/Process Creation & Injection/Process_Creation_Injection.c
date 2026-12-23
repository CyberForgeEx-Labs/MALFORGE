#include <windows.h>
#include <stdio.h>

// Typedef for CreateProcessInternalW (undocumented API).
typedef DWORD (WINAPI *pCreateProcessInternalW)(
    DWORD unknown1,                    // Usually 0
    LPCWSTR lpApplicationName,
    LPWSTR lpCommandLine,
    LPSECURITY_ATTRIBUTES lpProcessAttributes,
    LPSECURITY_ATTRIBUTES lpThreadAttributes,
    BOOL bInheritHandles,
    DWORD dwCreationFlags,
    LPVOID lpEnvironment,
    LPCWSTR lpCurrentDirectory,
    LPSTARTUPINFOW lpStartupInfo,
    LPPROCESS_INFORMATION lpProcessInformation,
    DWORD unknown2                     // Usually 0
);

int main(int argc, char* argv[])
{
    // Optional: pass the DLL to inject as argv[1]. Default is a placeholder.
    wchar_t dllPath[MAX_PATH] = L"DLL_NAME";
    HANDLE hProcess = NULL;
    HANDLE hThread = NULL;
    DWORD exitCode = 0;
    int rc = 1;

    // Load kernel32.dll and get address of CreateProcessInternalW
    HMODULE hKernel32 = LoadLibrary("kernel32.dll");
    if (hKernel32 == NULL) {
        printf("[ERROR] Failed to load kernel32.dll\n");
        return 1;
    }

    pCreateProcessInternalW CreateProcessInternalW = (pCreateProcessInternalW)GetProcAddress(hKernel32, "CreateProcessInternalW");
    if (CreateProcessInternalW == NULL) {
        printf("[ERROR] Failed to get CreateProcessInternalW address\n");
        FreeLibrary(hKernel32);
        return 1;
    }

    // Prepare parameters for process creation (e.g., launch notepad.exe suspended)
    wchar_t appName[] = L"C:\\Windows\\System32\\notepad.exe";
    wchar_t cmdLine[] = L"notepad.exe";  // Or NULL if appName includes args

    STARTUPINFOW si = {0};
    si.cb = sizeof(si);

    PROCESS_INFORMATION pi = {0};

    // Create suspended process
    DWORD creationFlags = CREATE_SUSPENDED;  // Suspend to allow injection

    DWORD result = CreateProcessInternalW(
        0,                  // unknown1
        appName,
        cmdLine,
        NULL,               // Process attributes
        NULL,               // Thread attributes
        FALSE,              // Inherit handles
        creationFlags,
        NULL,               // Environment
        NULL,               // Current directory
        &si,
        &pi,
        0                   // unknown2
    );

    if (result == 0) {
        printf("[ERROR] CreateProcessInternalW failed with error: %lu\n", GetLastError());
        FreeLibrary(hKernel32);
        return 1;
    }

    printf("[+] Process created successfully. PID: %lu\n", pi.dwProcessId);
    hProcess = pi.hProcess;
    hThread = pi.hThread;

    if (argc > 1) {
        MultiByteToWideChar(CP_ACP, 0, argv[1], -1, dllPath, MAX_PATH);
    } else {
        printf("[!] No DLL path given; using placeholder '%ls'. Pass a real DLL path as argv[1].\n", dllPath);
    }

    // Allocate memory in target process for DLL path
    SIZE_T dllPathLen = (wcslen(dllPath) + 1) * sizeof(wchar_t);
    LPVOID remoteAddr = VirtualAllocEx(pi.hProcess, NULL, dllPathLen, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (remoteAddr == NULL) {
        printf("[ERROR] VirtualAllocEx failed: %lu\n", GetLastError());
        goto cleanup;
    }

    // Write DLL path to remote process
    if (!WriteProcessMemory(pi.hProcess, remoteAddr, dllPath, dllPathLen, NULL)) {
        printf("[ERROR] WriteProcessMemory failed: %lu\n", GetLastError());
        goto cleanup;
    }

    // Get address of LoadLibraryW in kernel32.dll
    HMODULE hKernel32Remote = GetModuleHandle("kernel32.dll");  // Local, assume same in remote
    FARPROC loadLibraryAddr = GetProcAddress(hKernel32Remote, "LoadLibraryW");

    // Create remote thread to call LoadLibraryW with the DLL path
    HANDLE hRemoteThread = CreateRemoteThread(pi.hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)loadLibraryAddr, remoteAddr, 0, NULL);
    if (hRemoteThread == NULL) {
        printf("[ERROR] CreateRemoteThread failed: %lu\n", GetLastError());
        goto cleanup;
    }

    // Wait for injection thread to finish
    WaitForSingleObject(hRemoteThread, INFINITE);
    if (GetExitCodeThread(hRemoteThread, &exitCode) && exitCode != 0) {
        printf("[+] DLL injected successfully (LoadLibraryW returned non-zero).\n");
    } else {
        printf("[!] Remote thread finished but LoadLibraryW returned 0 (injection failed).\n");
    }
    CloseHandle(hRemoteThread);

    // Resume the main thread
    ResumeThread(pi.hThread);
    printf("[FINISHED] Process resumed.\n");
    rc = 0;

cleanup:
    // Cleanup: terminate the demo process and release handles.
    if (hProcess) {
        TerminateProcess(hProcess, 0);
        CloseHandle(hProcess);
    }
    if (hThread) {
        CloseHandle(hThread);
    }
    FreeLibrary(hKernel32);

    return rc;
}
