#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void Demo_OpenProcessToken();
void Demo_AdjustTokenPrivileges();
void Demo_DuplicateToken();
void QueryTokenInformation(HANDLE hToken);
void DisplayTokenPrivileges(HANDLE hToken);
void DisplayTokenGroups(HANDLE hToken);
void DisplayTokenUser(HANDLE hToken);
const char* PrivilegeToString(LUID priv);

// Helper function to convert LUID privilege to readable string
const char* PrivilegeToString(LUID priv) {
    char privName[256];
    DWORD size = sizeof(privName);
    
    if (LookupPrivilegeNameA(NULL, &priv, privName, &size)) {
        // Return common privilege names
        if (strcmp(privName, "SeDebugPrivilege") == 0)
            return "SeDebugPrivilege (Debug programs)";
        if (strcmp(privName, "SeBackupPrivilege") == 0)
            return "SeBackupPrivilege (Backup files)";
        if (strcmp(privName, "SeRestorePrivilege") == 0)
            return "SeRestorePrivilege (Restore files)";
        if (strcmp(privName, "SeShutdownPrivilege") == 0)
            return "SeShutdownPrivilege (Shutdown system)";
        if (strcmp(privName, "SeTakeOwnershipPrivilege") == 0)
            return "SeTakeOwnershipPrivilege (Take ownership)";
        
        static char buffer[300];
        snprintf(buffer, sizeof(buffer), "%s", privName);
        return buffer;
    }
    return "Unknown Privilege";
}

/*
 * OpenProcessToken
 * Opens a token associated with a process for inspection
 * Legitimate Use: Security auditing, permission checking
 */
void Demo_OpenProcessToken() 
{
    printf("\n[+] OpenProcessToken Demonstration.\n");

    HANDLE hToken = NULL;
    HANDLE hProcess = GetCurrentProcess();

    printf("[*] Opening current process token for QUERY access...\n");
    
    // Open token with QUERY access only (read-only, safe operation)
    BOOL result = OpenProcessToken(
        hProcess,           // Handle to current process
        TOKEN_QUERY,        // Query access only (read-only)
        &hToken            // Receives token handle
    );

    if (!result) {
        printf("[!] OpenProcessToken failed: %lu\n", GetLastError());
        return;
    }

    printf("[+] Successfully opened process token\n");
    printf("[+] Token Handle: 0x%p\n", hToken);
    printf("[*] Access Rights: TOKEN_QUERY (Read-only inspection)\n\n");

    // Query and display token information
    QueryTokenInformation(hToken);

    CloseHandle(hToken);
    printf("[*] Token handle closed\n");
}

/*
 * Display comprehensive token information
 */
void QueryTokenInformation(HANDLE hToken) {
    printf("\n--- TOKEN INFORMATION ---\n\n");
    
    DisplayTokenUser(hToken);
    DisplayTokenPrivileges(hToken);
    DisplayTokenGroups(hToken);
}

/*
 * Display token user (who owns this token)
 */
void DisplayTokenUser(HANDLE hToken) {
    DWORD dwLength = 0;
    TOKEN_USER* pTokenUser = NULL;
    
    // Get required buffer size
    GetTokenInformation(hToken, TokenUser, NULL, 0, &dwLength);
    pTokenUser = (TOKEN_USER*)malloc(dwLength);
    
    if (GetTokenInformation(hToken, TokenUser, pTokenUser, dwLength, &dwLength)) {
        char userName[256] = {0};
        char domainName[256] = {0};
        DWORD userSize = sizeof(userName);
        DWORD domainSize = sizeof(domainName);
        SID_NAME_USE sidType;
        
        if (LookupAccountSidA(NULL, pTokenUser->User.Sid, userName, &userSize,
                              domainName, &domainSize, &sidType)) {
            printf("Token Owner: %s\\%s\n", domainName, userName);
        }
    }
    
    free(pTokenUser);
}

/*
 * Display token privileges and their states
 */
void DisplayTokenPrivileges(HANDLE hToken) {
    DWORD dwLength = 0;
    TOKEN_PRIVILEGES* pPrivileges = NULL;
    
    printf("\nToken Privileges:\n");
    printf("%-50s %s\n", "Privilege Name", "State");
    printf("---------------------------------------------------------------\n");
    
    // Get required buffer size
    GetTokenInformation(hToken, TokenPrivileges, NULL, 0, &dwLength);
    pPrivileges = (TOKEN_PRIVILEGES*)malloc(dwLength);
    
    if (GetTokenInformation(hToken, TokenPrivileges, pPrivileges, dwLength, &dwLength)) {
        for (DWORD i = 0; i < pPrivileges->PrivilegeCount; i++) {
            const char* privName = PrivilegeToString(pPrivileges->Privileges[i].Luid);
            const char* state = (pPrivileges->Privileges[i].Attributes & SE_PRIVILEGE_ENABLED) 
                                ? "ENABLED" : "DISABLED";
            printf("%-50s %s\n", privName, state);
        }
    }
    
    free(pPrivileges);
}

/*
 * Display token groups (group memberships)
 */
void DisplayTokenGroups(HANDLE hToken) {
    DWORD dwLength = 0;
    TOKEN_GROUPS* pGroups = NULL;
    
    printf("\nToken Groups (first 5):\n");
    printf("---------------------------------------------------------------\n");
    
    // Get required buffer size
    GetTokenInformation(hToken, TokenGroups, NULL, 0, &dwLength);
    pGroups = (TOKEN_GROUPS*)malloc(dwLength);
    
    if (GetTokenInformation(hToken, TokenGroups, pGroups, dwLength, &dwLength)) {
        DWORD displayCount = (pGroups->GroupCount < 5) ? pGroups->GroupCount : 5;
        
        for (DWORD i = 0; i < displayCount; i++) {
            char groupName[256] = {0};
            char domainName[256] = {0};
            DWORD groupSize = sizeof(groupName);
            DWORD domainSize = sizeof(domainName);
            SID_NAME_USE sidType;
            
            if (LookupAccountSidA(NULL, pGroups->Groups[i].Sid, groupName, &groupSize,
                                  domainName, &domainSize, &sidType)) {
                printf("  %s\\%s\n", domainName, groupName);
            }
        }
        
        if (pGroups->GroupCount > 5) {
            printf("  ... and %lu more groups\n", pGroups->GroupCount - 5);
        }
    }
    
    free(pGroups);
}

/*
 * AdjustTokenPrivileges (Query Mode)
 * Shows how to inspect whether a privilege is held without enabling it.
 * Auditing what privileges could be enabled.
 */
void Demo_AdjustTokenPrivileges() {
    printf("\n[+]AdjustTokenPrivileges (Query Mode)\n\n");

    HANDLE hToken = NULL;
    
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
        printf("[!] OpenProcessToken failed: %lu\n", GetLastError());
        return;
    }

    printf("[*] Looking up SeDebugPrivilege status (read-only)...\n");

    // Lookup the LUID for SeDebugPrivilege
    TOKEN_PRIVILEGES tp = {0};
    tp.PrivilegeCount = 1;
    
    if (!LookupPrivilegeValueA(NULL, "SeDebugPrivilege", &tp.Privileges[0].Luid)) {
        printf("[!] LookupPrivilegeValue failed: %lu\n", GetLastError());
        CloseHandle(hToken);
        return;
    }

    // Query the current privilege list read-only: no token mutation.
    DWORD dwLength = 0;
    GetTokenInformation(hToken, TokenPrivileges, NULL, 0, &dwLength);
    TOKEN_PRIVILEGES* pPrivs = (TOKEN_PRIVILEGES*)malloc(dwLength);
    if (!pPrivs) {
        printf("[!] Out of memory\n");
        CloseHandle(hToken);
        return;
    }

    if (GetTokenInformation(hToken, TokenPrivileges, pPrivs, dwLength, &dwLength)) {
        BOOL held = FALSE;
        for (DWORD i = 0; i < pPrivs->PrivilegeCount; i++) {
            if (pPrivs->Privileges[i].Luid.LowPart == tp.Privileges[0].Luid.LowPart &&
                pPrivs->Privileges[i].Luid.HighPart == tp.Privileges[0].Luid.HighPart) {
                held = TRUE;
                DWORD attr = pPrivs->Privileges[i].Attributes;
                printf("[+] SeDebugPrivilege is present in the token (state: %s, attributes: 0x%08lX)\n",
                       (attr & SE_PRIVILEGE_ENABLED) ? "ENABLED" : "DISABLED", attr);
            }
        }
        if (!held) {
            printf("[!] SeDebugPrivilege is not held by this process token\n");
            printf("[*] This is normal for non-elevated processes\n");
        }
    } else {
        printf("[!] GetTokenInformation(TokenPrivileges) failed: %lu\n", GetLastError());
    }

    printf("\n[*] IMPORTANT: No privileges were modified (read-only query)\n");
    printf("[*] To enable a privilege you already hold, AdjustTokenPrivileges is required;\n");
    printf("[*] this demonstration does not call it.\n");

    free(pPrivs);
    CloseHandle(hToken);
}

/*
 * DuplicateToken (Inspection Mode)
 * Creates a duplicate token for safe inspection without affecting original.
 */
void Demo_DuplicateToken() {
    printf("\n [+]DuplicateToken (Inspection Mode)\n");


    HANDLE hToken = NULL;
    HANDLE hDuplicateToken = NULL;

    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_DUPLICATE | TOKEN_QUERY, &hToken)) {
        printf("[!] OpenProcessToken failed: %lu\n", GetLastError());
        return;
    }

    printf("[*] Creating duplicate token for inspection...\n");
    
    // Create duplicate impersonation token
    BOOL result = DuplicateToken(
        hToken,                      // Source token
        SecurityIdentification,      // Identification level (lowest, safest)
        &hDuplicateToken            // Duplicate token
    );

    if (!result) {
        printf("[!] DuplicateToken failed: %lu\n", GetLastError());
        CloseHandle(hToken);
        return;
    }

    printf("[+] Successfully created duplicate token\n");
    printf("[+] Original Token: 0x%p\n", hToken);
    printf("[+] Duplicate Token: 0x%p\n", hDuplicateToken);
    printf("[*] Impersonation Level: SecurityIdentification (read-only)\n\n");

    // Compare token information
    printf("--- COMPARING TOKENS ---\n\n");
    
    printf("Original Token Information:\n");
    DisplayTokenPrivileges(hToken);
    
    printf("\n\nDuplicate Token Information:\n");
    DisplayTokenPrivileges(hDuplicateToken);

    printf("\n[*] Duplicate token can be inspected safely\n");
    printf("[*] SecurityIdentification level prevents misuse\n");

    CloseHandle(hDuplicateToken);
    CloseHandle(hToken);
}


int main(int argc, char* argv[]) {

    printf("\nWINDOWS TOKEN MANIPULATION DEMONSTRATION\n");


    // Run demonstrations
    Demo_OpenProcessToken();
    Demo_AdjustTokenPrivileges();
    Demo_DuplicateToken();


    printf("\nDEMONSTRATION COMPLETE\n");

    printf("Press Enter to exit...");
    getchar();

    return 0;
}