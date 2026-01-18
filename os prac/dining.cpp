#include <iostream>
using namespace std;

#define MAX_PHILOSOPHERS 10
#define THINKING 0
#define HUNGRY 1
#define EATING 2

int state[MAX_PHILOSOPHERS];  // Stores state of each philosopher
int forks[MAX_PHILOSOPHERS];  // 0 = free, 1 = taken

void delay(int seconds) {
    long count = 100000 * seconds;
    for (long i = 0; i < count; i++) { }
}

void philosopher(int id, int num_philosophers) {
    cout << "Philosopher " << id + 1 << " is THINKING." << endl;
    delay(1);

    cout << "Philosopher " << id + 1 << " is HUNGRY." << endl;
    state[id] = HUNGRY;

    if (forks[id] == 0 && forks[(id + 1) % num_philosophers] == 0) {
        forks[id] = 1;  // Pick left fork
        forks[(id + 1) % num_philosophers] = 1; // Pick right fork
        state[id] = EATING;
        cout << "Philosopher " << id + 1 << " is EATING." << endl;
        delay(2);  // Eating takes time
        forks[id] = 0; // Release left fork
        forks[(id + 1) % num_philosophers] = 0; // Release right fork
        cout << "Philosopher " << id + 1 << " is DONE EATING." << endl;
    } else {
        cout << "Philosopher " << id + 1 << " is WAITING (forks not available)." << endl;
    }
    cout << endl;
}

int main() {
    int num_philosophers;
    cin >> num_philosophers;

    if (num_philosophers < 1 || num_philosophers > MAX_PHILOSOPHERS) {
        cout << "Invalid number of philosophers." << endl;
        return -1;
    }

    for (int i = 0; i < num_philosophers; i++) {
        forks[i] = 0;  // Fork is free
        state[i] = THINKING;
    }

    for (int i = 0; i < num_philosophers; i++) {
        philosopher(i, num_philosophers);
    }

    return 0;
}
