
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
using namespace std;

class Semaphore
{
private:
    int S;
    mutex mtx;
    condition_variable cv;

public:
    Semaphore(int initial_value)
    {
        S = initial_value;
    }

    void wait()
    {
        unique_lock<mutex> lock(mtx);

        cv.wait(lock, [this]()
        {
            return S > 0;
        });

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
};

Semaphore S(1);
int shared_variable = 0;

void process1()
{
    for (int i = 0; i < 5; i++)
    {
        S.wait();

        shared_variable++;

        cout << "Process 1: "
             << shared_variable << endl;

        S.signal();
    }
}

void process2()
{
    for (int i = 0; i < 5; i++)
    {
        S.wait();

        shared_variable++;

        cout << "Process 2: "
             << shared_variable << endl;

        S.signal();
    }
}

int main()
{
    thread t1(process1);
    thread t2(process2);

    t1.join();
    t2.join();

    cout << "Final Value: "
         << shared_variable << endl;

    return 0;
}
