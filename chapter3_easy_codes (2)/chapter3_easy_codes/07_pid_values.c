/* Topic: getpid() and fork() return value
   Linux: gcc 07_pid_values.c -o run && ./run
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pid = fork();
    int my_pid = getpid();

    if (pid == 0) {
        printf("Child: fork return value = %d\n", pid);
        printf("Child: my PID = %d\n", my_pid);
    }
    else if (pid > 0) {
        printf("Parent: child PID = %d\n", pid);
        printf("Parent: my PID = %d\n", my_pid);
        wait(NULL);
    }

    return 0;
}