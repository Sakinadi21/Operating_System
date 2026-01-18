#include <stdio.h>
int main()
{
  int bt[10],wt[10],ct[10],tat[10],i,j,n;
  float avg_wt=0;
 // printf("Enter number of process :\n");
  scanf("%d",&n);
//  printf("Enter burst time of process:\n");
  for(int i=0;i<n;i++){
  //  printf(" P %d :",i+1);
    scanf("%d",&bt[i]);
  }
    wt[0]=0;
    for(i=1;i<n;i++){
        wt[i]=wt[i-1]+bt[i-1];
    }
   printf("Process\t Burst Time \t Waiting Time\n");
    for(i=0;i<n;i++){
        printf("P%d\t\t\t %d\t\t\t\t %d \t\t\n",i+1,bt[i],wt[i]);
        avg_wt =avg_wt+wt[i];
    }
    
    printf("Average Waiting Time:%.2f\n",avg_wt/n);
  return 0;
}