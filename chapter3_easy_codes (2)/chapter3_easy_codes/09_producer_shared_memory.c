/* Topic: Shared Memory - Producer
   First run this program, then run 10_consumer_shared_memory.c.
   Linux:
   gcc 09_producer_shared_memory.c -o producer -lrt
   ./producer
*/
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

int main() {
    const int SIZE = 4096;
    const char *name = "/OS";
    int fd;
    char *ptr;

    // Create shared memory
    fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        return 1;
    }

    // Set shared memory size
    ftruncate(fd, SIZE);

    // Connect shared memory to this process
    ptr = mmap(NULL, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Producer writes a message
    strcpy(ptr, "Hello World!");

    printf("Producer wrote: %s\n", ptr);

    munmap(ptr, SIZE);
    close(fd);
    return 0;
}