#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
using namespace std;

int S = 1;
mutex mtx;
condition_variable cv;
int counter = 0;

void wait()
{
    unique_lock<mutex> lock(mtx);
    while (S <= 0)
    {
        cv.wait(lock);
    }
    S--;
}

void signal()
{
    {
        lock_guard<mutex> lock(mtx);
        S++;
    }
    cv.notify_one();
}

void process(int id)
{
    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        wait();

        // Critical Section
        counter++;
        cout << "Process " << id
             << " Counter = " << counter << endl;

        // Exit Section
        signal();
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
