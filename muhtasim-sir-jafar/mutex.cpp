
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

atomic<int> lock(0);
int shared_variable = 0;

void acquire(atomic<int> *L)
{
    while (L->exchange(1) == 1)
    {
    
    }
}

void release(atomic<int> *L)
{
    L->store(0);
}

void process1()
{
    for (int i = 0; i < 5; i++)
    {
        acquire(&lock);
        shared_variable++;
        cout << "Process 1: " << shared_variable << endl;
        release(&lock);
    }
}

void process2()
{
    for (int i = 0; i < 5; i++)
    {
        acquire(&lock);
        shared_variable++;
        cout << "Process 2: " << shared_variable << endl;
        release(&lock);
    }
}

int main()
{
    thread t1(process1);
    thread t2(process2);

    t1.join();
    t2.join();

    cout << "Final Value: " << shared_variable << endl;

    return 0;
}
