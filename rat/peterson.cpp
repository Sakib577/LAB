
#include <iostream>
#include <thread>
using namespace std;

bool flag[2] = {false, false};
int turn;
int counter = 0;

// Process function
void process(int id)           
{
    int other = 1 - id;

    for (int i = 0; i < 5; i++)
    {
        // Entry Section
        flag[id] = true;
        turn = other;

        while (flag[other] && turn == other)
        {
            // Wait
        }

        // Critical Section
        counter++;
        cout << "Process " << id
             << " Counter = " << counter << endl;

        // Exit Section
        flag[id] = false;
    }
}

int main()
{
    thread t1(process, 0);
    thread t2(process, 1);

    t1.join();
    t2.join();

    cout << "\nFinal Counter = " << counter << endl;

    return 0;
}
