
#include <stdio.h>
#include <windows.h>

int main() {

    STARTUPINFO si = {0};
    PROCESS_INFORMATION pi = {0};

    si.cb = sizeof(si);

    char command[] = "cmd.exe /c pause";

    if (!CreateProcessA(
        NULL,
        command,
        NULL, NULL, FALSE,
        CREATE_NEW_CONSOLE,
        NULL, NULL, &si, &pi
    )) {
        printf("Process creation failed\n");
        return 1;
    }

    printf("Waiting for child process...\n");

    WaitForSingleObject(pi.hProcess, INFINITE);

    printf("Child Complete\n");

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}
