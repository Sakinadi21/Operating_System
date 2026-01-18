#include <stdio.h>
int main()
{
    int p[10], at[10], bt[10], wt[10], ct[10], tat[10], i, j, n, ct_sum = 0, tat_sum = 0, bt_sum = 0, at_sum = 0;
    float avg_wt = 0;

    scanf("%d", &n);  // Number of processes
    
    // Input Arrival Times
    for(i = 0; i < n; i++) {
        scanf("%d", &at[i]);
        p[i] = i + 1;  // Assign process numbers
    }

    // Input Burst Times
    for(i = 0; i < n; i++) {
        scanf("%d", &bt[i]);
    }

    // Sorting based on Arrival Time (Bubble Sort)
    for(i = 0; i < n; i++) {
        for(j = i + 1; j < n; j++) {
            if(at[i] > at[j]) {
                // Swap Arrival Time
                int temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                // Swap Burst Time
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                // Swap Process ID
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Calculating Completion Times and Turnaround Times
    for(i = 0; i < n; i++) {
        ct_sum += bt[i];
        ct[i] = ct_sum;  // Set the completion time
        tat[i] = ct[i] - at[i];  // Turnaround time
        tat_sum += tat[i];  // Sum of Turnaround Times
    }

    // Calculating Waiting Times
    for(i = 0; i < n; i++) {
        wt[i] = tat[i] - bt[i];  // Waiting time = Turnaround time - Burst time
        avg_wt += wt[i];  // Sum of Waiting Times
    }

    // Printing Results
    printf("Process\tBurst Time\tWaiting Time\tCompletion Time\tTurnaround Time\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t\t%d\n", p[i], bt[i], wt[i], ct[i], tat[i]);
    }

    // Print Average Waiting Time
    printf("Average Waiting Time: %.2f\n", avg_wt / n);

    return 0;
}
