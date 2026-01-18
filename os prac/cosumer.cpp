#include <iostream>
using namespace std;

#define MAX_BUFFER_SIZE 10

int buffer[MAX_BUFFER_SIZE]; // Simulated buffer
int buffer_count;            // Number of items currently in buffer
int buffer_size;             // Maximum buffer size

void delay(int seconds) {
    long count = 100000 * seconds;
    for (long i = 0; i < count; i++) { }
}

void consume_item() {
    if (buffer_count > 0) {
        cout << "Consumer is CONSUMING." << endl;
        delay(1);
        int item = buffer[buffer_count - 1];
        buffer_count--;
        cout << "Consumer CONSUMED item " << item
             << " (Buffer: " << buffer_count << "/" << buffer_size << ")." << endl;
    } else {
        cout << "Buffer is EMPTY. Cannot consume more items." << endl;
    }
    cout << endl;
}

int main() {
   // cout << "Enter current buffer count: ";
    cin >> buffer_count;

 //   cout << "Enter buffer size (max " << MAX_BUFFER_SIZE << "): ";
    cin >> buffer_size;

    int num_to_consume;
 //   cout << "Enter number of items to consume: ";
    cin >> num_to_consume;

    // Consume only as many items as are in the buffer
    int items_to_consume = (num_to_consume < buffer_count) ? num_to_consume : buffer_count;

    for (int i = 0; i < items_to_consume; i++) {
        consume_item();
    }

    if (num_to_consume > buffer_count) {
        cout << "Cannot consume " << num_to_consume 
             << " items. Buffer only had " << buffer_count << " items." << endl;
    }

    return 0;
}
