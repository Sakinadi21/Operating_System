#include <iostream>
using namespace std;
int main(){
    int n,i,qt,count=0,temp;
    int sq=0;
    int bt[10],wt[10],tat[10],rem_bt[10];
    float awt=0,atat=0;

    cin>>n;
    for(i=0;i<n;i++)
    {
        cin>>bt[i];
        rem_bt[i]=bt[i];
    }
    cin>>qt;
    while(1)
    {
        for(i=0,count=0;i<n;i++)
        {
            temp=qt;
            if(rem_bt ==0)
            {
                count++;
                continue;
            }

            if(rem_bt[i] >qt) 
            {
                rem_bt[i]=-qt;
                sq += qt;
            }
            else
            {
                temp = rem_bt[i];
                rem_bt[i]=0;
                sq +=temp;
                tat[i] =sq;
            }
        }
        if(count==n)
        break;
    }
    cout << "\nProcess\t Burst Time\tWaiting time\tTurnAround Time\n";

    for(i=0;i<n;i++)
    {
        wt[i]=tat[i] -bt[i];
        awt += wt[i];
        atat += tat[i];

        cout <<"P"<<i+1<<"\t"
        <<bt[i]<<"\t\t"
        <<wt[i]<<"\t\t"
        <<tat[i]<<endl;
    }

    awt /=n;
    atat/=n;

    cout<<"\n Average waiting time ="<<awt;
    cout<<"\nAverage turnaround time="<<atat<<endl;
    return 0;

}