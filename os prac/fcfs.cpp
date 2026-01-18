#include <iostream>
// Include C++ input/output library

using namespace std;
// So that we can use cin and cout without std::

#define MAX 30
// Maximum number of processes

int main()
{
    int n, i, j;
    // n = number of processes
    // i, j = loop counters

    int bt[MAX], wt[MAX], tat[MAX];
    // bt[] = burst time of each process
    // wt[] = waiting time of each process
    // tat[] = turnaround time of each process

    float awt = 0, atat = 0;
    // awt = average waiting time
    // atat = average turnaround time

    // ---------- Input ----------
    //cout << "Enter the number of processes: ";
    cin >> n;

   // cout << "Enter the burst time for each process:\n";
    for (i = 0; i < n; i++)
        cin >> bt[i];
    // bt[i] stores the burst time of process i

    // ---------- FCFS Calculation ----------
    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";

    for (i = 0; i < n; i++)
    {
        wt[i] = 0;  // Initialize waiting time to 0
        tat[i] = 0; // Initialize turnaround time to 0

        // Waiting time = sum of burst times of all previous processes
        for (j = 0; j < i; j++)
        {
            wt[i] = wt[i] + bt[j];
        }

        // Turnaround time = waiting time + burst time of current process
        tat[i] = wt[i] + bt[i];

        // Add to total waiting time
        awt = awt + wt[i];

        // Add to total turnaround time
        atat = atat + tat[i];

        // Print process details
        cout << "P" << i + 1 << "\t"
             << bt[i] << "\t\t"
             << wt[i] << "\t\t"
             << tat[i] << endl;
    }

    // ---------- Average Calculation ----------
    awt = awt / n;
    atat = atat / n;

    cout << "\nAverage Waiting Time = " << awt << endl;
    cout << "Average Turnaround Time = " << atat << endl;

    return 0;
}
