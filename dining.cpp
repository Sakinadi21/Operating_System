#include <stdio.h>
#include <stdlib.h>
#define MAX_PHILOSOPHERS 10  
#define THINKING 0
#define HUNGRY 1
#define EATING 2
int state[MAX_PHILOSOPHERS];  
int forks[MAX_PHILOSOPHERS]; 
void delay(int seconds) {
    long int count = 100000 * seconds; 
    for (long int i = 0; i < count; i++) {
    }
}
void philosopher(int id,int num_philosophers) {
    printf("Philosopher %d is THINKING.\n",id+1);
    delay(1); 
    printf("Philosopher %d is HUNGRY.\n",id+1);
    state[id]=HUNGRY;
    if (forks[id]==0 &&forks[(id+1)%num_philosophers]==0) {
        forks[id]=1;  
        forks[(id+1)%num_philosophers]=1; 
        state[id]=EATING;
        printf("Philosopher %d is EATING.\n",id+1);
        delay(2); 
        forks[id]=0; 
        forks[(id+1) % num_philosophers]=0;  
        printf("Philosopher %d is DONE EATING.\n",id+1);
    } else {
        printf("Philosopher %d is WAITING (forks not available).\n",id+1);
    }
    printf("\n");
}
int main() {
    int num_philosophers;
    scanf("%d",&num_philosophers);
    if (num_philosophers<1||num_philosophers>MAX_PHILOSOPHERS) {
        printf("Invalid number of philosophers.Please enter a number between 1 and %d.\n", MAX_PHILOSOPHERS);
        return -1;
    }
    for (int i=0;i<num_philosophers;i++) {
        forks[i]=0;  
        state[i]=THINKING; 
    }
    for (int i=0;i< num_philosophers;i++) {
        philosopher(i,num_philosophers);  
    }
    return 0;
}