#include <iostream>
using namespace std;

int main() {
    int n, m;
    cin >> n; // number of pages
    int pages[n];
    for (int i = 0; i < n; i++) cin >> pages[i]; // reference string

    cin >> m; // number of frames
    int frames[m], lastUsed[m];
    for (int i = 0; i < m; i++) { 
        frames[i] = -1;   // empty frame
        lastUsed[i] = -1; // last used time
    }

    int faults = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        bool hit = false;

        // check if page is in frames
        for (int j = 0; j < m; j++) {
            if (frames[j] == page) {
                hit = true;          // page hit
                lastUsed[j] = i;     // update last used index
                break;
            }
        }

        if (!hit) { // page fault
            // find LRU frame to replace
            int lruIndex = 0;
            for (int j = 1; j < m; j++)
                if (lastUsed[j] < lastUsed[lruIndex])
                    lruIndex = j;

            frames[lruIndex] = page;
            lastUsed[lruIndex] = i;
            faults++;
            cout << page << " -> Miss | ";
        } else {
            cout << page << " -> Hit | ";
        }

        // print frames
        for (int j = 0; j < m; j++)
            if (frames[j] != -1) cout << frames[j] << " ";
        cout << endl;
    }

    cout << "Total Page Faults: " << faults << endl;
    return 0;
}
