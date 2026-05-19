#include <stdio.h>

struct Process
{
    int pid;
    int at;
    int bt;
    int rt;
    int ct;
    int tat;
    int wt;
};

int main() {
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for(int i=0; i<n; i++){
        printf("\nEnter for PID %d\n", i+1);

        printf("Enter Arrival Time: ");
        scanf("%d", &p[i].at);

        printf("Enter Burst Time: ");
        scanf("%d", &p[i].bt);

        p[i].pid = i+1;
        p[i].rt = p[i].bt;
    }

    int tq;

    printf("Enter Quantum Time: ");
    scanf("%d", &tq);

    int completed = 0;
    int curr_time = 0;

    while (completed < n) {
        int executed = 0;

        for(int i = 0; i<n; i++) {
            if(p[i].at<=curr_time && p[i].rt>0) {
                executed = 1;
                
                if(p[i].rt>tq) {
                    curr_time += tq;
                    p[i].rt -= tq;
                }
                else {
                    curr_time += p[i].rt;
                    p[i].rt = 0;

                    p[i].ct = curr_time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;

                    completed++;
                }
            }
        }

        if(!executed) {
            curr_time++;
        }
    }
    
    int total_tat = 0;
    int total_wt = 0;

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    for(int j = 0; j<n; j++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[j].pid, p[j].at, p[j].bt, p[j].ct, p[j].tat, p[j].wt);
        total_tat += p[j].tat;
        total_wt += p[j].wt;
    }

    printf("Average TAT: %.2f", (float)total_tat/n);
    printf("Average WT: %.2f", (float)total_wt/n);

    return 0;
}
