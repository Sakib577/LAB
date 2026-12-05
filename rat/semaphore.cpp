
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

atomic<int> S(1);
int counter = 0;

void wait(atomic<int> *s)
{
    while (s->load() <= 0)
    {
        this_thread::yield();
    }
    s->fetch_sub(1);
}

void signal(atomic<int> *s)
{
    s->fetch_add(1);
}

void process(int id)
{
    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        wait(&S);

        // Critical Section
        counter++;
        cout << "Process " << id
             << " Counter = " << counter << endl;

        // Exit Section
        signal(&S);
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

