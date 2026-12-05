/* Topic: fork() creates separate copies of variables
   Linux: gcc 08_nums_line_X_Y.c -o run && ./run
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int nums[5] = {0, 1, 2, 3, 4};
    int i;
    int pid = fork();

    if (pid == 0) {
        // Child changes its own array
        for (i = 0; i < 5; i++) {
            nums[i] = nums[i] * (-i);
            printf("CHILD: %d ", nums[i]);
        }
        printf("\n");
    }
    else if (pid > 0) {
        wait(NULL);
        // Parent array remains unchanged
        for (i = 0; i < 5; i++) {
            printf("PARENT: %d ", nums[i]);
        }
        printf("\n");
    }

    return 0;
}