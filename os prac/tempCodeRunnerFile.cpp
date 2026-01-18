#include <iostream>
using namespace std;

#define MAX 10 // Maximum number of processes and resources

int main() {
    int n, m; // n = number of processes, m = number of resource types
    int i, j, k;

    // Arrays
    int alloc[MAX][MAX]; // alloc[i][j] = resources of type j allocated to process i
    int maxm[MAX][MAX];  // maxm[i][j] = maximum demand of process i for resource j
    int need[MAX][MAX];  // need[i][j] = remaining need of process i for resource j
    int avail[MAX];      // available[j] = available amount of resource j

    int finish[MAX];     // finish[i] = 1 if process i can finish safely
    int safeSeq[MAX];    // store the safe sequence

    // cout << "Enter number of processes: ";
    cin >> n;
    // cout << "Enter number of resources: ";
    cin >> m;

    // ---------- Input Allocation Matrix ----------
    // cout << "Enter Allocation Matrix (Allocated resources for each process):\n";
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            cin >> alloc[i][j];

    // ---------- Input Maximum Matrix ----------
    // cout << "Enter Maximum Matrix (Maximum demand of each process):\n";
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            cin >> maxm[i][j];

    // ---------- Input Available Resources ----------
    // cout << "Enter Available Resources:\n";
    for (j = 0; j < m; j++)
        cin >> avail[j];

    // ---------- Calculate Need Matrix ----------
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            need[i][j] = maxm[i][j] - alloc[i][j]; // remaining need = max - allocated
        }
    }

    // Initialize finish array
    for (i = 0; i < n; i++)
        finish[i] = 0;

    int count = 0; // number of processes finished
    int safeIndex = 0; // index for safe sequence

    // ---------- Banker's Algorithm ----------
    while (count < n) {
        bool found = false;

        for (i = 0; i < n; i++) {
            if (finish[i] == 0) { // if process is not finished
                bool canRun = true;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        canRun = false; // can't run if need > available
                        break;
                    }
                }

                if (canRun) {
                    // Process i can run safely
                    for (j = 0; j < m; j++)
                        avail[j] += alloc[i][j]; // release its resources

                    safeSeq[safeIndex++] = i; // add process to safe sequence
                    finish[i] = 1;            // mark as finished
                    count++;
                    found = true;
                }
            }
        }

        if (!found) {
            // If no process could run, system is unsafe
            cout << "System is NOT in a safe state.\n";
            return 0;
        }
    }

    // ---------- Print Safe Sequence ----------
    cout << "\nSystem is in a safe state.\nSafe sequence is: ";
    for (i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";
    cout << endl;

    return 0;
}
