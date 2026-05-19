#include <stdio.h>

struct Process
{
    int pid;
    int at;
    int bt;
    int wt;
    int tat;
    int ct;
};


int main() {
    int num_proc, i, j;
    struct Process temp;

    printf("Enter the number of processes: ");
    scanf("%d", &num_proc);

    struct Process p[num_proc];
    printf("Enter pid, at and bt \n");
    for(int i = 0; i<=num_proc; i++) {
        printf("Process %d \n", i + 1);
        printf("Arrival time ");
        scanf("%d", &p[i].at);
        printf("Burst Time ");
        scanf("%d", &p[i].bt);
        p[i].pid = i+1;
    }

    for(i = 0; i < num_proc - 1; i++) {
        for(j = i + 1; j < num_proc; j++) {
            if(p[i].at > p[j].at) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    int current_time = 0;

    for(i = 0; i < num_proc; i++) {
        if(current_time < p[i].at)
            current_time = p[i].at;

        p[i].ct = current_time + p[i].bt;
        current_time = p[i].ct;

        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }

    float total_tat = 0, total_wt = 0;

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < num_proc; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].at,
               p[i].bt,
               p[i].ct,
               p[i].tat,
               p[i].wt);

        total_tat += p[i].tat;
        total_wt += p[i].wt;
    }

    printf("\nAverage Turnaround Time = %.2f", total_tat / num_proc);
    printf("\nAverage Waiting Time = %.2f\n", total_wt / num_proc);

    return 0;
}
