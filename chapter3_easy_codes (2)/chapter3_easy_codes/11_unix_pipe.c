/* Topic: UNIX Ordinary Pipe
   Parent sends a message to child through a pipe.
   Linux: gcc 11_unix_pipe.c -o run && ./run
*/
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];                  // fd[0] = read, fd[1] = write
    char message[] = "Greetings";
    char received[30] = {0};

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    int pid = fork();

    if (pid > 0) {
        // Parent writes to pipe
        close(fd[0]);           // Parent does not read
        write(fd[1], message, strlen(message) + 1);
        close(fd[1]);
        wait(NULL);
    }
    else if (pid == 0) {
        // Child reads from pipe
        close(fd[1]);           // Child does not write
        read(fd[0], received, sizeof(received));
        printf("Child received: %s\n", received);
        close(fd[0]);
    }

    return 0;
}