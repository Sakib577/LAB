/* Topic: fork() inside a loop
   Linux: gcc 05_fork_in_loop.c -o run && ./run
*/
#include <stdio.h>
#include <unistd.h>

int main() {
    int i;

    for (i = 0; i < 4; i++) {
        fork();   // Every current process creates a child
    }

    printf("Hello\n");
    return 0;
}

/* Total processes = 2^4 = 16
   New child processes = 15 */