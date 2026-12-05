
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

atomic<int> S(1);
int shared_variable = 0;

void wait(atomic<int> *S)
{
    while (S->load() <= 0)
    {
        
    }

    S->fetch_sub(1);
}

void signal(atomic<int> *S)
{
    S->fetch_add(1);
}

void process1()
{
    for (int i = 0; i < 5; i++)
    {
        wait(&S);
        shared_variable++;
        cout << "Process 1: " << shared_variable << endl;
        signal(&S);
    }
}

void process2()
{
    for (int i = 0; i < 5; i++)
    {
        wait(&S);
        shared_variable++;
        cout << "Process 2: " << shared_variable << endl;

        signal(&S);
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
