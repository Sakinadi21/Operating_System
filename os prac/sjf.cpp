#include <iostream>
// Include C++ input/output library

using namespace std;
// So that we can use cin and cout without std::

#define MAX 30
// Maximum number of processes

int main() {
    int n, i, j, t;
    // n = number of processes
    // i, j = loop counters
    // t = temporary variable for swapping

    int p[MAX], bt[MAX], wt[MAX], tat[MAX];
    // p[] = process numbers
    // bt[] = burst times
    // wt[] = waiting times
    // tat[] = turnaround times

    float awt = 0, atat = 0;
    // awt = average waiting time
    // atat = average turnaround time

    // ---------- Input ----------
    // cout << "Enter the number of processes: ";
    cin >> n;

    // cout << "Enter the process numbers:\n";
    for (i = 0; i < n; i++)
        cin >> p[i];

    // cout << "Enter the burst time of each process:\n";
    for (i = 0; i < n; i++)
        cin >> bt[i];

    // ---------- SJF Sorting ----------
    // Sorting processes based on burst time (ascending)
    for (i = 0; i < n; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (bt[j] > bt[j + 1]) {
                // Swap burst times
                t = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = t;

                // Swap corresponding process numbers
                t = p[j];
                p[j] = p[j + 1];
                p[j + 1] = t;
            }
        }
    }

    // ---------- Calculate Waiting Time and Turnaround Time ----------
    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";

    for (i = 0; i < n; i++) {
        wt[i] = 0;   // Initialize waiting time
        tat[i] = 0;  // Initialize turnaround time

        // Waiting time = sum of burst times of all previous processes
        for (j = 0; j < i; j++) {
            wt[i] += bt[j];
        }

        // Turnaround time = waiting time + burst time of current process
        tat[i] = wt[i] + bt[i];

        // Add to total waiting and turnaround times for average calculation
        awt += wt[i];
        atat += tat[i];

        // Print process info
        cout << p[i] << "\t" 
             << bt[i] << "\t\t" 
             << wt[i] << "\t\t" 
             << tat[i] << endl;
    }

    // ---------- Calculate Averages ----------
    awt /= n;
    atat /= n;

    cout << "\nAverage Waiting Time = " << awt << endl;
    cout << "Average Turnaround Time = " << atat << endl;

    return 0;
}
