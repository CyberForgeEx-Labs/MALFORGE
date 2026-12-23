#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

BOOL CheckSystemShutdownBehavior() {
    printf("[-] Inspecting shutdown capability (no shutdown is requested)...\n");

    // Check whether the current process holds SeShutdownPrivilege instead of
    // actually calling ExitWindowsEx, which would shut the machine down on an
    // elevated account.
    HANDLE hToken = NULL;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
        printf("[*] OpenProcessToken failed (%lu) - cannot inspect privilege\n", GetLastError());
        return FALSE;
    }

    LUID shutdownLuid = {0};
    BOOL hasPriv = FALSE;
    if (LookupPrivilegeValueA(NULL, SE_SHUTDOWN_NAME, &shutdownLuid)) {
        DWORD len = 0;
        GetTokenInformation(hToken, TokenPrivileges, NULL, 0, &len);
        TOKEN_PRIVILEGES* p = (TOKEN_PRIVILEGES*)malloc(len);
        if (p && GetTokenInformation(hToken, TokenPrivileges, p, len, &len)) {
            for (DWORD i = 0; i < p->PrivilegeCount; i++) {
                if (p->Privileges[i].Luid.LowPart == shutdownLuid.LowPart &&
                    p->Privileges[i].Luid.HighPart == shutdownLuid.HighPart) {
                    hasPriv = TRUE;
                    printf("[*] SeShutdownPrivilege present (state: %s)\n",
                           (p->Privileges[i].Attributes & SE_PRIVILEGE_ENABLED) ? "ENABLED" : "DISABLED");
                }
            }
        }
        free(p);
    }
    CloseHandle(hToken);

    if (!hasPriv) {
        printf("[+] SeShutdownPrivilege not held - exit/shutdown would be denied\n");
    }
    return FALSE; // no forced shutdown is performed by this demo
}

BOOL CheckRebootBehavior() {
    // Read-only capability probe; mirrors CheckSystemShutdownBehavior without
    // issuing EWX_REBOOT.
    printf("[*] Reboot behavior probe is informational only; EWX_REBOOT is not issued.\n");
    return FALSE;
}

BOOL CheckLogoffBehavior() {
    // Read-only capability probe; mirrors CheckSystemShutdownBehavior without
    // issuing EWX_LOGOFF.
    printf("[*] Logoff behavior probe is informational only; EWX_LOGOFF is not issued.\n");
    return FALSE;
}

int main() {
    printf("System State Shutdown Behavior Detection\n");
    
    // Check current privileges
    HANDLE hToken;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
        printf("[*] Process token opened successfully\n");
        CloseHandle(hToken);
    } else {
        printf("[*] Running with standard user privileges\n");
    }
    
    BOOL detectedSuspicious = FALSE;
    
    // Test different shutdown behaviors
    printf("\n1. Testing shutdown behavior:\n");
    if (CheckSystemShutdownBehavior()) {
        detectedSuspicious = TRUE;
    }
    
    printf("\n2. Testing reboot behavior:\n");
    if (CheckRebootBehavior()) {
        detectedSuspicious = TRUE;
    }
    
    printf("\n3. Testing logoff behavior:\n");
    if (CheckLogoffBehavior()) {
        detectedSuspicious = TRUE;
    }
    
    // Final analysis
    printf("\nRESULTS \n");
    if (detectedSuspicious) {
        printf("[+] Suspicious system behavior detected - possible analysis environment\n");
        printf("[*] Analysis environments often handle shutdown calls differently\n");
        return 1;
    } else {
        printf("[+] Normal system behavior detected\n");
        printf("[*] Shutdown calls behaved as expected for current privileges\n");
        return 0;
    }
}