
#include <iostream>
#include <thread>
#include <semaphore>
using namespace std;

counting_semaphore<1> sem(1);
int counter = 0;

void process(int id)
{
    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        sem.acquire();

        // Critical Section
        counter++;
        cout << "Process " << id
             << " Counter = " << counter << endl;

        // Exit Section
        sem.release();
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

