
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <chrono>
using namespace std;

int counter = 0;

sem_t mutexLock;

void process(int id)
{
    for (int i = 0; i < 2; i++)
    {
        // Entry Section
        sem_wait(&mutexLock);

        // Critical Section
        cout << "Process " << id << " entered" << endl;

        counter++;

        cout << "Counter = " << counter << endl;

        // Exit Section
        sem_post(&mutexLock);

        // Remainder Section
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

int main()
{
    // Initialize Binary Semaphore
    sem_init(&mutexLock, 0, 1);

    // Create two threads
    thread t1(process, 1);
    thread t2(process, 2);

    // Wait for both threads
    t1.join();
    t2.join();

    cout << "Final Counter = " << counter << endl;

    // Destroy semaphore
    sem_destroy(&mutexLock);

    return 0;
}
