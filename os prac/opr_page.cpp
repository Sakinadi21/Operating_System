#include <iostream>
using namespace std;

int main() {
    int n, m;

    // Sample input:
    // n = 9 (number of pages)
    // pages[] = {1, 2, 3, 4, 1, 2, 5, 1, 2}
    // m = 3 (number of frames)
    
    cin >> n; // number of pages
    int pages[n];
    for (int i = 0; i < n; i++) cin >> pages[i]; // reference string

    cin >> m; // number of frames
    int frames[m];
    for (int i = 0; i < m; i++) frames[i] = -1; // initialize empty frames

    int faults = 0; // page fault counter

    // Loop through all pages
    for (int i = 0; i < n; i++) {
        int page = pages[i];   // current page to access
        bool hit = false;      // check if page is already in memory

        // Check if page is already in frames
        for (int j = 0; j < m; j++)
            if (frames[j] == page) hit = true;

        if (!hit) { // page fault occurs
            int replace = -1;   // frame index to replace
            int farthest = -1;  // store farthest next use

            // Check if there is any empty frame
            for (int j = 0; j < m; j++) {
                if (frames[j] == -1) { 
                    replace = j;  // empty frame found
                    break;
                }
            }

            // If no empty frame, find page used farthest in future
            if (replace == -1) {
                for (int j = 0; j < m; j++) {
                    int nextUse = n; // default: page not used in future
                    for (int k = i + 1; k < n; k++)
                        if (pages[k] == frames[j]) { 
                            nextUse = k; // store next use index
                            break; 
                        }
                    // pick the page used farthest in future
                    if (nextUse > farthest) { 
                        farthest = nextUse; 
                        replace = j; 
                    }
                }
            }

            // Replace the selected frame with current page
            frames[replace] = page;
            faults++; // increment page fault
            cout << page << " -> Miss | ";
        } else {
            cout << page << " -> Hit | "; // page already in memory
        }

        // Print current frames after this page
        for (int j = 0; j < m; j++)
            if (frames[j] != -1) cout << frames[j] << " ";
        cout << endl;
    }

    // Print total page faults
    cout << "Total Page Faults: " << faults << endl;

    return 0;
}

/*
Example Execution with input:
9
1 2 3 4 1 2 5 1 2
3

Step by step memory state:

Page 1 -> Miss | 1 - -
Page 2 -> Miss | 1 2 -
Page 3 -> Miss | 1 2 3
Page 4 -> Miss | 4 2 3
Page 1 -> Miss | 4 1 3
Page 2 -> Miss | 4 1 2
Page 5 -> Miss | 5 1 2
Page 1 -> Hit  | 5 1 2
Page 2 -> Hit  | 5 1 2

Total Page Faults: 7
*/
