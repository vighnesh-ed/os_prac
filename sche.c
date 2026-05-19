#include <stdio.h>
#include <limits.h>

#define MAX 20

typedef struct {
    int pid;
    int at;
    int bt;
    int rt;
    int pr;
    int ct;
    int tat;
    int wt;
    int completed;
} Process;

void print(Process p[], int n) {
    float avg_tat = 0, avg_wt = 0;

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i=0;i<n;i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        avg_tat += p[i].tat;
        avg_wt += p[i].wt;

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nAverage TAT = %.2f", avg_tat/n);
    printf("\nAverage WT = %.2f\n", avg_wt/n);
}

void fcfs(Process p[], int n) {

    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(p[i].at > p[j].at){
                Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }

    int time = 0;

    for(int i=0;i<n;i++) {
        if(time < p[i].at)
            time = p[i].at;

        time += p[i].bt;
        p[i].ct = time;
    }

    print(p,n);
}

void sjf_np(Process p[], int n) {

    int completed = 0, time = 0;

    while(completed < n) {

        int idx = -1;
        int min = INT_MAX;

        for(int i=0;i<n;i++) {
            if(p[i].at <= time && !p[i].completed && p[i].bt < min) {
                min = p[i].bt;
                idx = i;
            }
        }

        if(idx != -1) {
            time += p[idx].bt;
            p[idx].ct = time;
            p[idx].completed = 1;
            completed++;
        }
        else
            time++;
    }

    print(p,n);
}

void srtf(Process p[], int n) {

    int time = 0, completed = 0;

    while(completed < n) {

        int idx = -1;
        int min = INT_MAX;

        for(int i=0;i<n;i++) {
            if(p[i].at <= time && p[i].rt > 0 && p[i].rt < min) {
                min = p[i].rt;
                idx = i;
            }
        }

        if(idx != -1) {
            p[idx].rt--;
            time++;

            if(p[idx].rt == 0) {
                p[idx].ct = time;
                completed++;
            }
        }
        else
            time++;
    }

    print(p,n);
}

void priority_np(Process p[], int n) {

    int time = 0, completed = 0;

    while(completed < n) {

        int idx = -1;
        int highest = INT_MAX;

        for(int i=0;i<n;i++) {
            if(p[i].at <= time && !p[i].completed && p[i].pr < highest) {
                highest = p[i].pr;
                idx = i;
            }
        }

        if(idx != -1) {
            time += p[idx].bt;
            p[idx].ct = time;
            p[idx].completed = 1;
            completed++;
        }
        else
            time++;
    }

    print(p,n);
}

void priority_p(Process p[], int n) {

    int time = 0, completed = 0;

    while(completed < n) {

        int idx = -1;
        int highest = INT_MAX;

        for(int i=0;i<n;i++) {
            if(p[i].at <= time && p[i].rt > 0 && p[i].pr < highest) {
                highest = p[i].pr;
                idx = i;
            }
        }

        if(idx != -1) {

            p[idx].rt--;
            time++;

            if(p[idx].rt == 0) {
                p[idx].ct = time;
                completed++;
            }
        }
        else
            time++;
    }

    print(p,n);
}

void round_robin(Process p[], int n, int tq) {

    int time = 0, completed = 0;

    while(completed < n) {

        int done = 1;

        for(int i=0;i<n;i++) {

            if(p[i].rt > 0 && p[i].at <= time) {

                done = 0;

                if(p[i].rt > tq) {
                    time += tq;
                    p[i].rt -= tq;
                }
                else {
                    time += p[i].rt;
                    p[i].rt = 0;
                    p[i].ct = time;
                    completed++;
                }
            }
        }

        if(done)
            time++;
    }

    print(p,n);
}

int main() {

    Process p[MAX], temp[MAX];
    int n, choice, tq;

    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++) {

        printf("\nProcess %d\n", i+1);

        p[i].pid = i+1;

        printf("Arrival Time: ");
        scanf("%d",&p[i].at);

        printf("Burst Time: ");
        scanf("%d",&p[i].bt);

        printf("Priority: ");
        scanf("%d",&p[i].pr);

        p[i].rt = p[i].bt;
        p[i].completed = 0;
    }

    while(1) {

        for(int i=0;i<n;i++)
            temp[i] = p[i];

        printf("\nCPU Scheduling Menu\n");
        printf("1. FCFS\n");
        printf("2. SJF (Non Preemptive)\n");
        printf("3. SJF (Preemptive - SRTF)\n");
        printf("4. Priority (Non Preemptive)\n");
        printf("5. Priority (Preemptive)\n");
        printf("6. Round Robin\n");
        printf("7. Exit\n");

        printf("Choice: ");
        scanf("%d",&choice);

        switch(choice) {

            case 1:
                fcfs(temp,n);
                break;

            case 2:
                sjf_np(temp,n);
                break;

            case 3:
                srtf(temp,n);
                break;

            case 4:
                priority_np(temp,n);
                break;

            case 5:
                priority_p(temp,n);
                break;

            case 6: 
                printf("Enter Time Quantum: ");
                scanf("%d",&tq);
                round_robin(temp,n,tq);
                break;

            case 7:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}