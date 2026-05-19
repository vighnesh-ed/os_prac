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
    
    printf("Enter the number of processes\n");
    scanf("%d", &n);

    struct Process p[n];

    for(int i = 0; i < n; i++) {
        printf("\nEnter for Pid %d\n", i+1);

        printf("Arrival time: ");
        scanf("%d",&p[i].at);

        printf("Burst time: ");
        scanf("%d", &p[i].bt);

        p[i].pid = i+1;
        p[i].rt = p[i].bt;
    }

    int curr_time = 0;
    int completed = 0;
    int shortest;
    int found;

    while(completed != n) {
        shortest = -1;
        found = 0;

        for(int i = 0; i<n; i++) {
            if(p[i].at <= curr_time && p[i].rt > 0) {
                if(!found || p[i].rt < p[shortest].rt) {
                    shortest = i;
                    found = 1;
                }
            }
        }

        if(!found) {
            curr_time++;
            continue;
        }

        p[shortest].rt--;

        if(p[shortest].rt == 0) {
            completed++;
            p[shortest].ct = curr_time+1;
            p[shortest].tat = p[shortest].ct - p[shortest].at;
            p[shortest].wt = p[shortest].tat - p[shortest].bt;
        }

        curr_time++;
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
