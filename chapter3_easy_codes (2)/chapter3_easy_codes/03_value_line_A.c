/* Topic: fork() and separate memory
   Question: What is printed by the parent?
   Linux: gcc 03_value_line_A.c -o run && ./run
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int value = 5;

int main() {
    int pid = fork();

    if (pid == 0) {
        value = value + 15;   // Changes only child's copy
    }
    else if (pid > 0) {
        wait(NULL);
        printf("PARENT: value = %d\n", value);
    }

    return 0;
}