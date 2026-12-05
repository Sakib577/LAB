
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

atomic<int> lock(0);
int counter = 0;

int compareAndSwap(atomic<int> *value, int expected, int new_value)
{
    int temp = expected;
    value->compare_exchange_strong(temp, new_value);
    return temp;
}

void process(int id)
{
    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        while (compareAndSwap(&lock, 0, 1) != 0)
        {
            this_thread::yield();
        }

        // Critical Section
        counter++;
        cout << "Process " << id
             << " Counter = " << counter << endl;

        // Exit Section
        lock = 0;
    }
}

int main()
{
    thread t1(process, 1);
    thread t2(process, 2);

    t1.join();
    t2.join();

    cout << "Final Counter = " << counter << endl;

    return 0;
}
