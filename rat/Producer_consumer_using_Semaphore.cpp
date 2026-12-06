
#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore.h>
#include <chrono>
using namespace std;

const int N = 6;

int buffer[N];
int in = 0, out = 0;
int item = 1;

sem_t empty_sem, full_sem;
mutex mutexLock;

// Producer
void producer()
{
    for (int i = 0; i < 8; i++)
    {
        sem_wait(&empty_sem);
        mutexLock.lock();

        buffer[in] = item;
        cout << "Produced: " << item << endl;

        item++;
        in = (in + 1) % N;

        mutexLock.unlock();
        sem_post(&full_sem);

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

// Consumer
void consumer()
{
    for (int i = 0; i < 8; i++)
    {
        sem_wait(&full_sem);
        mutexLock.lock();

        int x = buffer[out];
        cout << "Consumed: " << x << endl;

        out = (out + 1) % N;

        mutexLock.unlock();
        sem_post(&empty_sem);

        this_thread::sleep_for(chrono::milliseconds(150));
    }
}

int main()
{
    sem_init(&empty_sem, 0, N);
    sem_init(&full_sem, 0, 0);

    thread p(producer);
    thread c(consumer);

    p.join();
    c.join();

    sem_destroy(&empty_sem);
    sem_destroy(&full_sem);

    cout << "All items completed!" << endl;

    return 0;
}
