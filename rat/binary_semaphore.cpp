
#include <iostream>
#include <windows.h>
using namespace std;

int counter = 0;

HANDLE mutexLock;

DWORD WINAPI process(LPVOID p)
{
    int id = *(int*)p;

    for (int i = 0; i < 2; i++)
    {
        // Entry Section
        WaitForSingleObject(mutexLock, INFINITE);

        // Critical Section
        cout << "Process " << id << " entered" << endl;

        counter++;

        cout << "Counter = " << counter << endl;

        // Exit Section
        ReleaseSemaphore(mutexLock, 1, NULL);

        // Remainder Section
        Sleep(100);
    }

    return 0;
}

int main()
{
    int p1 = 1, p2 = 2;

    // Initialize Binary Semaphore
    mutexLock = CreateSemaphore(NULL, 1, 1, NULL);

    // Create two threads
    HANDLE t1 = CreateThread(NULL, 0, process, &p1, 0, NULL);
    HANDLE t2 = CreateThread(NULL, 0, process, &p2, 0, NULL);

    // Wait for both threads
    WaitForSingleObject(t1, INFINITE);
    WaitForSingleObject(t2, INFINITE);

    cout << "Final Counter = " << counter << endl;

    // Close handles
    CloseHandle(t1);
    CloseHandle(t2);
    CloseHandle(mutexLock);

    return 0;
}
