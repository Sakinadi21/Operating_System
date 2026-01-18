#include <iostream>
using namespace std;

#define MAX 30

int main() {
    int n;
    int p[MAX], bt[MAX], at[MAX], rem_bt[MAX], wt[MAX], tat[MAX];
    float awt = 0, atat = 0;

    //cout << "Enter number of processes: ";
    cin >> n;

 //   cout << "Enter process numbers:\n";
    for(int i = 0; i < n; i++)
        cin >> p[i];

  //  cout << "Enter arrival times:\n";
    for(int i = 0; i < n; i++)
        cin >> at[i];

  //  cout << "Enter burst times:\n";
    for(int i = 0; i < n; i++) {
        cin >> bt[i];
        rem_bt[i] = bt[i];  // remaining burst time initially = burst time
    }

    int completed = 0, t = 0;  // completed = number of finished processes, t = current time
    int min_rem_bt, idx;

    while(completed != n) {
        // Find process with minimum remaining burst time at current time
        min_rem_bt = 100000;  // effectively infinity
        idx = -1;

        for(int i = 0; i < n; i++) {
            if(at[i] <= t && rem_bt[i] > 0) {
                if(rem_bt[i] < min_rem_bt) {
                    min_rem_bt = rem_bt[i];
                    idx = i;
                }
            }
        }

        if(idx == -1) {
            // No process has arrived → CPU idle
            t++;
            continue;
        }

        // Execute process for 1 unit time
        rem_bt[idx]--;
        t++;

        // If process finished
        if(rem_bt[idx] == 0) {
            completed++;
            tat[idx] = t - at[idx];       // Turnaround time = finish time - arrival
            wt[idx] = tat[idx] - bt[idx]; // Waiting time = turnaround - burst
        }
    }

    // Print results
    cout << "\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for(int i = 0; i < n; i++) {
        awt += wt[i];
        atat += tat[i];
        cout << p[i] << "\t" << at[i] << "\t" << bt[i] << "\t" 
             << wt[i] << "\t" << tat[i] << endl;
    }

    awt /= n;
    atat /= n;

    cout << "\nAverage Waiting Time = " << awt << endl;
    cout << "Average Turnaround Time = " << atat << endl;

    return 0;
}
