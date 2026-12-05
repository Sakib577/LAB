
#include <iostream>
#include <atomic>
#include <thread>
using namespace std;

atomic<int> lock(0);

int CAS(atomic<int> *value, int expected, int new_value)
{
    int temp = expected;

    value->compare_exchange_strong(temp, new_value);

    return temp;
}

void process(int id)
{
    while (CAS(&lock, 0, 1) != 0)
    {
    
    }

    cout << "Process " << id
         << " is in Critical Section" << endl;

    lock = 0;
    cout << "Process " << id
         << " is in Remainder Section" << endl;
}

int main()
{
    thread t1(process, 1);
    thread t2(process, 2);
    thread t3(process, 3);

    t1.join();
    t2.join();
    t3.join();

    return 0;
}
