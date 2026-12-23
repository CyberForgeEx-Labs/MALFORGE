#include <windows.h>
#include <stdio.h>

void CheckDebugger_OutputDebugString() 
{
    printf("[*] Testing OutputDebugStringA behavior...\n");
    
    // Set unique error code
    SetLastError(0x12345678);  
    
    // Call OutputDebugStringA with a string
    OutputDebugStringA("Anti-Debug Check");
    
    // Get the error code immediately
    DWORD errorCode = GetLastError();
    
    printf("[*] GetLastError() returned: 0x%lX\n", errorCode);
    
    // Documented behavior: when no debugger is attached OutputDebugString sets
    // ERROR_INVALID_HANDLE (6). However, on modern Windows the error can also
    // remain unchanged, so an unchanged value is inconclusive rather than proof
    // that a debugger consumed the message.
    if (errorCode == ERROR_INVALID_HANDLE) {
        printf("[+] No debugger detected (ERROR_INVALID_HANDLE received).\n");
    } else if (errorCode != 0x12345678) {
        printf("[+] No debugger detected (error code: 0x%lX).\n", errorCode);
    } else {
        printf("[!] OutputDebugStringA left last-error unchanged (inconclusive).\n");
    }

    // Cross-check with the documented process-debug flags.
    BOOL remote = FALSE;
    CheckRemoteDebuggerPresent(GetCurrentProcess(), &remote);
    if (IsDebuggerPresent() || remote) {
        printf("[!] DEBUGGER DETECTED via IsDebuggerPresent/CheckRemoteDebuggerPresent.\n");
        ExitProcess(1);
    }
    printf("[+] IsDebuggerPresent/CheckRemoteDebuggerPresent report no debugger.\n");
}

int main() 
{
    CheckDebugger_OutputDebugString();
    printf("\n[+] OutputDebugString check passed!\n");    
    return 0;
}
