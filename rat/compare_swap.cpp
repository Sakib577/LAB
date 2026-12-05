
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

atomic<bool> lock(false);
int counter = 0;

void process(int id)
{
    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        while (lock.exchange(true))
        {
            // Wait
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

    cout << "Final Counter = " << counter << endl;

    return 0;
}
