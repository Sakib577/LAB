
#include <iostream>
#include <thread>
using namespace std;

bool flag[2] = {false, false};
int turn;

void process(int i)
{
    int j = 1 - i;

    while (true)
    {
        flag[i] = true;
        turn = j;

        while (flag[j] && turn == j)
        {
        
        }

        cout << "Process " << i
             << " is in Critical Section" << endl;

        flag[i] = false;

        cout << "Process " << i
             << " is in Remainder Section" << endl;

        break;
    }
}

int main()
{
    thread t1(process, 0);
    thread t2(process, 1);

    t1.join();
    t2.join();

    return 0;
}
