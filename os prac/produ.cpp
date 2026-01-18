#include <iostream>
using namespace std;

#define MAX_BUFFER_SIZE 10

int buffer[MAX_BUFFER_SIZE]; // Simulated buffer
int buffer_count = 0;        // Number of items currently in buffer
int buffer_size;             // Maximum buffer size

void delay(int seconds) {
    long count = 100000 * seconds;
    for (long i = 0; i < count; i++) { }
}

void produce_item(int item_number) {
    cout << "Producer is PRODUCING item " << item_number << "." << endl;
    delay(1);
    if (buffer_count < buffer_size) {
        buffer[buffer_count] = item_number;
        buffer_count++;
        cout << "Producer PRODUCED item " << item_number
             << " (Buffer: " << buffer_count << "/" << buffer_size << ")." << endl;
    } else {
        cout << "Producer is WAITING (buffer is FULL)." << endl;
    }
    cout << endl;
}

int main() {
    int num_items;
   // cout << "Enter number of items to produce: ";
    cin >> num_items;

 //   cout << "Enter buffer size (max " << MAX_BUFFER_SIZE << "): ";
    cin >> buffer_size;

    if (num_items < 1 || buffer_size < 1 || buffer_size > MAX_BUFFER_SIZE) {
        cout << "Invalid input!" << endl;
        return -1;
    }

    for (int i = 0; i < num_items; i++) {
        produce_item(i + 1);
    }

    return 0;
}
