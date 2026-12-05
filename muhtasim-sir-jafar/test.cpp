
#include <iostream>
#include <thread>
#include <atomic>
using namespace std;

atomic<bool> lock(false);
atomic<int> seat(1);

bool testAndSet(atomic<bool> *target)
{
    bool rv = target->exchange(true);
    return rv;
}

void student1()
{
    int i = 0;

    while (i < 1)
    {
        while (testAndSet(&lock))
        {
            
        }
        if(seat==0){
            cout<<"there are no seat available"<<endl;
            break;
        }
        cout << "student 1 is take the seat" << endl;
        seat--;
        lock = false;
        i++;
    }
}

void student2()
{
    int i = 0;

    while (i < 1)
    {
        while (testAndSet(&lock))
        {
            
        }
     if(seat==0){
            cout<<"there are no seat available"<<endl;
            break;
        }
        cout << "student 2 is take the seat" << endl;
        seat--;

        lock = false;

        i++;
    }
}

int main()
{
    thread t1(student1);
    thread t2(student2);

    t1.join();
    t2.join();

    return 0;
}
