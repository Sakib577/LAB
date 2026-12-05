
#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

mutex m;
int counter = 0;

void process(int id)
{
    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        m.lock();

        // Critical Section
        counter++;
        cout << "Process " << id
             << " Counter = " << counter << endl;

        // Exit Section
        m.unlock();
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
