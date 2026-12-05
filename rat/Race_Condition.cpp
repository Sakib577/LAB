
#include <bits/stdc++.h>
#include <thread>
using namespace std;

int balance = 1000;

void withdraw(int amount) {
    if (balance >= amount) {
        cout << "Withdrawal successful: " << amount << endl;

        balance = balance - amount;
    }
    else {
        cout << "Insufficient balance!" << endl;
    }
}

int main() {

    thread t1(withdraw, 700);
    thread t2(withdraw, 500);

    t1.join();
    t2.join();

    cout << "Final Balance: " << balance << endl;

    return 0;
}
