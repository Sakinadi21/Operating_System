#include <stdio.h>
#include <stdlib.h>
#define MAX_BUFFER_SIZE 10   
#define WAITING 0
#define PRODUCING 1
#define CONSUMING 2
int buffer[MAX_BUFFER_SIZE]; 
int buffer_count=0;    
int buffer_size;    
void delay(int seconds) {
    long int count = 100000*seconds;
    for (long int i=0;i<count; i++) {
    }
}
void produce_item(int item_number) {
    printf("Producer is PRODUCING item %d.\n",item_number);
    delay(1);
    if (buffer_count<buffer_size) {
        buffer[buffer_count]=item_number;
        buffer_count++;
        printf("Producer PRODUCED item %d (Buffer: %d/%d).\n",item_number, buffer_count, buffer_size);
    } else {
        printf("Producer is WAITING (buffer is FULL).\n");
    }
    printf("\n");
}
void consume_item(int consumption_number) {
    printf("Consumer is CONSUMING.\n");
    delay(1);
    if (buffer_count > 0) {
        int item = buffer[buffer_count - 1];
        buffer_count--;
        printf("Consumer CONSUMED item %d (Buffer: %d/%d).\n", item, buffer_count, buffer_size);
    } else {
        printf("Consumer is WAITING (buffer is EMPTY).\n");
    }
    printf("\n");
}
int main() {
    int num_items;
    scanf("%d", &num_items);
    if (num_items < 1) {
        printf("Invalid number of items.\n");
        return -1;
    }
    buffer_size = (num_items > 5) ? 5 : num_items;
    buffer_count = 0;
    printf("Items to process: %d\n", num_items);
    printf("Buffer size: %d\n\n", buffer_size);
    for (int i=0; i<num_items; i++) {
        produce_item(i+1);
        if (i<num_items) {
            consume_item(i+1);
        }
    }
    return 0;
}
