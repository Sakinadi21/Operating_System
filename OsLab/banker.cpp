#include <iostream>
using namespace std;
int main() {
    int n, m;
    //cout << "Enter the no. of processes and resources: ";
    cin >>n>>m;
    int claim[n][m],alloc[n][m],need[n][m];
    int resource[m],available[m];
    bool finish[n]={false};
   // cout << "Enter the claim matrix:\n";
    for (int i=0;i<n;i++)
        for (int j=0;j<m;j++)
            cin>>claim[i][j];
   // cout << "Enter the allocation matrix:\n";
    for (int i=0;i<n;i++)
        for (int j=0; j<m;j++)
            cin >> alloc[i][j];
   // cout << "Resource vector:";
    for (int j = 0; j < m; j++)
        cin >> resource[j];
    for (int j=0;j<m;j++) {
        int sum=0;
        for (int i=0;i<n;i++)
            sum+=alloc[i][j];
        available[j]=resource[j]-sum;}
    for (int i=0;i<n;i++)
        for (int j=0;j<m;j++)
            need[i][j]=claim[i][j]-alloc[i][j];
    int count=0;
    while (count<n) {
        bool found=false;
        for (int i=0;i<n;i++){
            if(!finish[i]){
                bool canExecute=true;
                for (int j=0;j<m;j++){
                    if(need[i][j]>available[j]) {
                        canExecute=false;
                        break;}}
                if(canExecute) {
                    cout<<"All the resources can be allocated to Process "<< i+1<< endl;
                    for (int j=0;j<m;j++)
                        available[j]+=alloc[i][j];
                    cout << "Available resources are : ";
                    for (int j=0;j<m;j++)
                        cout << available[j] << " ";
                    cout << endl;
                    cout << "process "<<i+1<<"executed?:y\n";
                    finish[i]=true;
                    found=true;
                    count++;
                }}}
        if (!found){
            cout<<"System is not in safe mode\n";
            return 0;
        }}
    cout<<"System is in safe mode\n";
    cout<<"The given state is safe state\n";
    return 0;
}
