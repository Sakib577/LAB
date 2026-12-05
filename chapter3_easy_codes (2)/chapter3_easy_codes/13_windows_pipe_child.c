/* Topic: Windows Anonymous Pipe - Child
   Compile as child.exe. It receives data sent by parent.exe.
*/
#include <stdio.h>
#include <windows.h>

int main() {
    char message[30] = {0};
    DWORD bytesRead;

    // Read from the pipe through standard input
    HANDLE readHandle = GetStdHandle(STD_INPUT_HANDLE);

    if (ReadFile(readHandle, message, sizeof(message), &bytesRead, NULL)) {
        printf("Child received: %s\n", message);
    }
    else {
        printf("Pipe reading failed\n");
    }

    return 0;
}