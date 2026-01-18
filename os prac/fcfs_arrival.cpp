#include <iostream>
// Includes input-output stream library
// Required for cin and cout

#define MAX 30
// Defines maximum number of processes

using namespace std;
// Allows using cin and cout without std::

int main()
// Program execution starts here
{
    int i, j, n;
    // i, j = loop counters
    // n = number of processes

    int bt[MAX], at[MAX], wt[MAX], tat[MAX];
    // bt[]  = burst time of processes
    // at[]  = arrival time of processes
    // wt[]  = waiting time of processes
    // tat[] = turnaround time of processes

    int ct[MAX];
    // ct[] = completion time of each process

    float awt = 0, atat = 0;
    // awt  = average waiting time
    // atat = average turnaround time

    // Read number of processes
    cin >> n;

    // Read burst time of each process
    for (i = 0; i < n; i++)
        cin >> bt[i];

    // Read arrival time of each process
    for (i = 0; i < n; i++)
        cin >> at[i];

    /* ---------- FCFS SORTING BASED ON ARRIVAL TIME ---------- */
    // FCFS requires processes to be executed in order of arrival
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            // If a process arrives later, swap it
            if (at[i] > at[j])
            {
                int temp = at[i];
                at[i] = at[j];
                at[j] = temp;
                // Swap arrival times

                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;
                // Swap burst times to keep mapping correct
            }
        }
    }

    // ---------- FIRST PROCESS CALCULATION ----------
    ct[0] = at[0] + bt[0];
    // Completion time = arrival time + burst time

    tat[0] = ct[0] - at[0];
    // Turnaround time = completion time − arrival time

    wt[0] = tat[0] - bt[0];
    // Waiting time = turnaround time − burst time

    // ---------- REMAINING PROCESS CALCULATION ----------
    for (i = 1; i < n; i++)
    {
        if (ct[i - 1] < at[i])
            // If CPU becomes idle
            ct[i] = at[i] + bt[i];
        else
            // If CPU is busy
            ct[i] = ct[i - 1] + bt[i];

        tat[i] = ct[i] - at[i];
        // Turnaround time formula

        wt[i] = tat[i] - bt[i];
        // Waiting time formula
    }

    // ---------- OUTPUT ----------
    cout << "\nProcess\tBurst\tArrival\tWaiting\tTurnaround\n";

    for (i = 0; i < n; i++)
    {
        awt += wt[i];
        // Add waiting time to total

        atat += tat[i];
        // Add turnaround time to total

        cout << "P" << i + 1 << "\t"
             << bt[i] << "\t"
             << at[i] << "\t"
             << wt[i] << "\t"
             << tat[i] << endl;
        // Print process details
    }

    awt /= n;
    // Calculate average waiting time

    atat /= n;
    // Calculate average turnaround time

    cout << "\nAverage Waiting Time = " << awt;
    cout << "\nAverage Turnaround Time = " << atat << endl;

    return 0;
    // End of program
}
