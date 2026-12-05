
#include <iostream>
#include <windows.h>
using namespace std;

const int N = 6;

int buffer[N];
int in = 0, out = 0;
int item = 1;

HANDLE empty_sem, full, mutexLock;

// Producer
DWORD WINAPI producer(LPVOID p)
{
    for (int i = 0; i < 8; i++)
    {
        WaitForSingleObject(empty_sem, INFINITE);
        WaitForSingleObject(mutexLock, INFINITE);

        buffer[in] = item;
        cout << "Produced: " << item << endl;

        item++;
        in = (in + 1) % N;

        ReleaseMutex(mutexLock);
        ReleaseSemaphore(full, 1, NULL);

        Sleep(50);
    }

    return 0;
}

// Consumer
DWORD WINAPI consumer(LPVOID p)
{
    for (int i = 0; i < 8; i++)
    {
        WaitForSingleObject(full, INFINITE);
        WaitForSingleObject(mutexLock, INFINITE);

        int x = buffer[out];
        cout << "Consumed: " << x << endl;

        out = (out + 1) % N;

        ReleaseMutex(mutexLock);
        ReleaseSemaphore(empty_sem, 1, NULL);

        Sleep(150);
    }

    return 0;
}

int main()
{
    empty_sem = CreateSemaphore(NULL, N, N, NULL);
    full = CreateSemaphore(NULL, 0, N, NULL);
    mutexLock = CreateMutex(NULL, FALSE, NULL);

    HANDLE p = CreateThread(NULL, 0, producer, NULL, 0, NULL);
    HANDLE c = CreateThread(NULL, 0, consumer, NULL, 0, NULL);

    WaitForSingleObject(p, INFINITE);
    WaitForSingleObject(c, INFINITE);

    CloseHandle(p);
    CloseHandle(c);
    CloseHandle(empty_sem);
    CloseHandle(full);
    CloseHandle(mutexLock);

    cout << "All items completed!" << endl;

    return 0;
}
