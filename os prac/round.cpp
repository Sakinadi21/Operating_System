#include <iostream>
using namespace std;

int main()
{
    int n, i, qt, count = 0, temp;
    int sq = 0;                       // system (current) time
    int bt[10], wt[10], tat[10], rem_bt[10];
    float awt = 0, atat = 0;

 //   cout << "Enter number of process: ";
    cin >> n;

  //  cout << "Enter the burst time of the process:\n";
    for (i = 0; i < n; i++)
    {
        cin >> bt[i];
        rem_bt[i] = bt[i];           // copy burst time
    }

   // cout << "Enter the time quantum: ";
    cin >> qt;

    // Round Robin Scheduling
    while (1)                        // infinite loop
    {
        for (i = 0, count = 0; i < n; i++)
        {
            temp = qt;

            if (rem_bt[i] == 0)
            {
                count++;             // process already finished
                continue;  
                //If a process is already finished, skip execution and move to the next one.          // move to next process
            }

            if (rem_bt[i] > qt)
            {
                rem_bt[i] -= qt;     // execute for time quantum
                sq += qt;            // update time
            }
            else
            {
                temp = rem_bt[i];    // remaining time less than qt
                rem_bt[i] = 0;
                sq += temp;          // process completes
                tat[i] = sq;         // turnaround time
            }
        }

        if (count == n)
            break;                   // all processes completed
        //When all processes are completed, stop the infinite loop.
        }

    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n";

    for (i = 0; i < n; i++)
    {
        wt[i] = tat[i] - bt[i];      // waiting time formula
        awt += wt[i];
        atat += tat[i];

        cout << "P" << i + 1 << "\t"
             << bt[i] << "\t\t"
             << wt[i] << "\t\t"
             << tat[i] << endl;
    }

    awt /= n;
    atat /= n;

    cout << "\nAverage waiting time = " << awt;
    cout << "\nAverage turnaround time = " << atat << endl;

    return 0;
}
