#include <stdio.h>

int main()
{
    int p[10], at[10], bt[10], wt[10], ct[10], tat[10], i, j, n, ct_sum = 0, tat_sum = 0, bt_sum = 0, at_sum = 0;
    float avg_wt = 0, avg_tat = 0;
  
    // Taking number of processes as input
    scanf("%d", &n);

    // Taking Arrival Time (AT) input
    for (int i = 0; i < n; i++) {
        scanf("%d", &at[i]);
    }

    // Taking Burst Time (BT) input
    for (int i = 0; i < n; i++) {
        scanf("%d", &bt[i]);
    }

    // Initializing process IDs
    for (int i = 0; i < n; i++) {
        p[i] = i + 1; // Process IDs: 1, 2, 3, ...
    }

    // Sorting based on Arrival Time (AT)
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (at[i] > at[j]) {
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

    // Calculating Completion Time (CT)
    for (i = 0; i < n; i++) {
        ct_sum += bt[i];
        ct[i] = ct_sum;
    }

    // Calculating Turnaround Time (TAT)
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        tat_sum += tat[i];
    }

    // Calculating Waiting Time (WT)
    for (i = 0; i < n; i++) {
        wt[i] = tat[i] - bt[i];
        avg_wt += wt[i];
    }

    // Printing results
    printf("Process\t Burst Time \t Waiting Time \t Completion Time \t Turnaround Time \n");
    for (i = 0; i < n; i++) {
        printf("P%d\t\t %d\t\t\t\t %d \t\t\t\t\t %d\t \t\t\t\t%d\n", p[i], bt[i], wt[i], ct[i], tat[i]);
    }

    // Calculating and printing averages
    avg_wt /= n;
    avg_tat = (float)tat_sum / n;

    printf("Average Waiting Time: %.2f\n", avg_wt);
    printf("Average Turnaround Time: %.2f\n", avg_tat);

    return 0;
}
