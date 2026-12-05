
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

atomic<bool> lock(false);

bool testAndSet(atomic<bool> *target)
{
    bool rv = target->exchange(true);
    return rv;
}

void process1()
{
    int i = 0;

    while (i < 5)
    {
        while (testAndSet(&lock))
        {
            
        }

        cout << "Process 1 is executing" << endl;

        lock = false;
        i++;
    }
}

void process2()
{
    int i = 0;

    while (i < 5)
    {
        while (testAndSet(&lock))
        {
            
        }

        cout << "Process 2 is executing" << endl;

        lock = false;

        i++;
    }
}

int main()
{
    thread t1(process1);
    thread t2(process2);

    t1.join();
    t2.join();

    return 0;
}
