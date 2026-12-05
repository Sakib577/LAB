/* Topic: Shared Memory - Consumer
   Run producer first, then this program.
   Linux:
   gcc 10_consumer_shared_memory.c -o consumer -lrt
   ./consumer
*/
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

int main() {
    const int SIZE = 4096;
    const char *name = "/OS";
    int fd;
    char *ptr;

    // Open the shared memory created by producer
    fd = shm_open(name, O_RDONLY, 0666);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }

    // Read-only connection to shared memory
    ptr = mmap(NULL, SIZE, PROT_READ, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    printf("Consumer read: %s\n", ptr);

    munmap(ptr, SIZE);
    close(fd);
    shm_unlink(name);   // Remove shared memory object
    return 0;
}