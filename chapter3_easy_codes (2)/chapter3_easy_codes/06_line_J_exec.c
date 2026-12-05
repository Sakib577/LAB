/* Topic: exec() replaces the child program
   Linux: gcc 06_line_J_exec.c -o run && ./run
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pid = fork();

    if (pid == 0) {
        // Child runs the ls command
        execlp("ls", "ls", NULL);

        // This line runs only if execlp() fails
        printf("LINE J\n");
    }
    else if (pid > 0) {
        wait(NULL);
        printf("Child Complete\n");
    }

    return 0;
}