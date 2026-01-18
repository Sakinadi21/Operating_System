#include <iostream>
using namespace std;

int main() {
    int n, m;
    cin >> n; // number of pages
    int pages[n];
    for (int i = 0; i < n; i++)
        cin >> pages[i]; // reference string

    cin >> m; // number of frames
    int frames[m];
    for (int i = 0; i < m; i++)
        frames[i] = -1; // empty frames

    int next = 0, faults = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        bool hit = false;

        // check if page is in memory
        for (int j = 0; j < m; j++)
            if (frames[j] == page)
                hit = true;

        if (!hit) {
            frames[next] = page; // replace page
            next = (next + 1) % m; // move FIFO pointer
            faults++;
            cout << page << " -> Miss | ";
        } else {
            cout << page << " -> Hit | ";
        }

        // print current frames
        for (int j = 0; j < m; j++)
            if (frames[j] != -1) cout << frames[j] << " ";
        cout << endl;
    }

    cout << "Total Page Faults: " << faults << endl;
    return 0;
}
