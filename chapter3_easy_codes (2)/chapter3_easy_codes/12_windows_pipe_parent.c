/* Topic: Windows Anonymous Pipe - Parent
   Windows only. Compile this file as parent.exe.
   Compile 13_windows_pipe_child.c as child.exe.
   Keep both EXE files in the same folder, then run parent.exe.
*/
#include <stdio.h>
#include <windows.h>

int main() {
    HANDLE readHandle, writeHandle;
    STARTUPINFO si = {0};
    PROCESS_INFORMATION pi = {0};
    SECURITY_ATTRIBUTES sa = {sizeof(SECURITY_ATTRIBUTES), NULL, TRUE};
    char message[] = "Greetings";
    DWORD written;

    si.cb = sizeof(si);

    // Create a pipe
    if (!CreatePipe(&readHandle, &writeHandle, &sa, 0)) {
        printf("Pipe creation failed\n");
        return 1;
    }

    // Child will receive the read end as standard input
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = readHandle;
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);

    // Child must not inherit parent's write handle
    SetHandleInformation(writeHandle, HANDLE_FLAG_INHERIT, 0);

    // Start child.exe
    if (!CreateProcess(NULL, "child.exe", NULL, NULL, TRUE, 0,
                       NULL, NULL, &si, &pi)) {
        printf("Child process creation failed\n");
        CloseHandle(readHandle);
        CloseHandle(writeHandle);
        return 1;
    }

    CloseHandle(readHandle);

    // Parent sends message
    WriteFile(writeHandle, message, sizeof(message), &written, NULL);
    CloseHandle(writeHandle);

    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return 0;
}