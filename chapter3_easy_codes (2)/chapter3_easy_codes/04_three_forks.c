/* Topic: Number of processes after 3 fork() calls
   Linux: gcc 04_three_forks.c -o run && ./run
*/
#include <stdio.h>
#include <unistd.h>

int main() {
    fork();   // Each existing process creates one child
    fork();
    fork();

    printf("Hello from a process\n");
    return 0;
}

/* Total processes = 2 x 2 x 2 = 8
   Newly created child processes = 8 - 1 = 7 */