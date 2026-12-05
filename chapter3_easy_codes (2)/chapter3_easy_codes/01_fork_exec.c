/* Topic: fork() and exec()
   Parent creates a child. Child runs the ls command.
   Linux/Ubuntu/Kali: gcc 01_fork_exec.c -o run && ./run
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pid = fork();   // Create a child process

    if (pid < 0) {
        printf("Process creation failed\n");
    }
    else if (pid == 0) {
        // Child process: replace itself with ls command
        execlp("ls", "ls", NULL);
    }
    else {
        // Parent waits until child finishes
        wait(NULL);
        printf("Child Complete\n");
    }

    return 0;
}
