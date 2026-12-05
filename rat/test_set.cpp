
#include <iostream>
#include <thread>
using namespace std;

bool lock = false;
int counter = 0;

// Test and Set Function
bool testAndSet()
{
    bool old = lock;
    lock = true;
    return old;
}

// Process Function
void process(int id)
{
    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        while (testAndSet())
        {
            this_thread::yield();
        }

        // Critical Section
        counter++;
        cout << "Process " << id
             << " Counter = " << counter << endl;

        // Exit Section
        lock = false;
    }
}

int main()
{
    thread t1(process, 1);
    thread t2(process, 2);

    t1.join();
    t2.join();

    cout << "\nFinal Counter = " << counter << endl;

    return 0;
}
