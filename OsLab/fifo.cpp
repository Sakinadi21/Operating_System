#include <iostream>
using namespace std;
int main() {
    int n,frames;
   // cout<<"Enter the length of reference string- ";
    cin>>n;
    int ref[n];
  //  cout<<"Enter the reference string -- ";
    for(int i=0; i<n;i++){
        cin>>ref[i];
    }
 // cout << "Enter no. of frames -- ";
    cin>>frames;
    int frame[frames];
    for (int i=0;i< frames; i++)
        frame[i]=-1;
    int pageFaults=0;
    int index=0;
    cout <<"The Page Replacement Process is -\n";
    for(int i=0;i<n;i++){
        bool hit=false;
        for(int j=0;j<frames;j++){
            if(frame[j]==ref[i]){
                hit=true;
                break;
            }
        }
   if(!hit) {
            frame[index]=ref[i];
            index=(index+1)%frames;
            pageFaults++;
            for (int j=0;j<frames;j++)
                cout<<frame[j]<< " ";
            cout <<"  PF No."<<pageFaults << endl;
        }
        else {
            for (int j=0;j<frames;j++)
                cout<< frame[j]<<" ";
            cout<<endl;
        }}
    cout<<"The number of Page Faults using FIFO are"<<pageFaults<<endl;
    return 0;
}
