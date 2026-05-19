#include <iostream>
#include <climits>

using namespace std;

#define MAX 20

struct Process {
    int pid;
    int at;
    int bt;
    int rt;
    int pr;
    int ct;
    int tat;
    int wt;
    int completed;
};

void print(Process p[], int n) {
    float avg_tat = 0, avg_wt = 0;

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        avg_tat += p[i].tat;
        avg_wt += p[i].wt;

        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;
    }

    cout << "\nAverage TAT = " << avg_tat / n;
    cout << "\nAverage WT = " << avg_wt / n << endl;
}

void fcfs(Process p[], int n) {
    for(int i = 0; i < n - 1; i++)
        for(int j = i + 1; j < n; j++)
            if(p[i].at > p[j].at) {
                Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }

    int time = 0;

    for(int i = 0; i < n; i++) {
        if(time < p[i].at)
            time = p[i].at;

        time += p[i].bt;
        p[i].ct = time;
    }

    print(p, n);
}

void sjf_np(Process p[], int n) {
    int completed = 0, time = 0;

    while(completed < n) {
        int idx = -1;
        int min = INT_MAX;

        for(int i = 0; i < n; i++) {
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
        } else {
            time++;
        }
    }

    print(p, n);
}

void srtf(Process p[], int n) {
    int time = 0, completed = 0;

    while(completed < n) {
        int idx = -1;
        int min = INT_MAX;

        for(int i = 0; i < n; i++) {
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
        } else {
            time++;
        }
    }

    print(p, n);
}

void priority_np(Process p[], int n) {
    int time = 0, completed = 0;

    while(completed < n) {
        int idx = -1;
        int highest = INT_MAX;

        for(int i = 0; i < n; i++) {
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
        } else {
            time++;
        }
    }

    print(p, n);
}

void priority_p(Process p[], int n) {
    int time = 0, completed = 0;

    while(completed < n) {
        int idx = -1;
        int highest = INT_MAX;

        for(int i = 0; i < n; i++) {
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
        } else {
            time++;
        }
    }

    print(p, n);
}

void round_robin(Process p[], int n, int tq) {
    int time = 0, completed = 0;

    while(completed < n) {
        int done = 1;

        for(int i = 0; i < n; i++) {
            if(p[i].rt > 0 && p[i].at <= time) {
                done = 0;

                if(p[i].rt > tq) {
                    time += tq;
                    p[i].rt -= tq;
                } else {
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

    print(p, n);
}

int main() {
    Process p[MAX], temp[MAX];
    int n, choice, tq;

    cout << "Enter number of processes: ";
    cin >> n;

    for(int i = 0; i < n; i++) {
        cout << "\nProcess " << i + 1 << endl;

        p[i].pid = i + 1;

        cout << "Arrival Time: ";
        cin >> p[i].at;

        cout << "Burst Time: ";
        cin >> p[i].bt;

        cout << "Priority: ";
        cin >> p[i].pr;

        p[i].rt = p[i].bt;
        p[i].completed = 0;
    }

    while(true) {
        for(int i = 0; i < n; i++)
            temp[i] = p[i];

        cout << "\nCPU Scheduling Menu\n";
        cout << "1. FCFS\n";
        cout << "2. SJF (Non Preemptive)\n";
        cout << "3. SJF (Preemptive - SRTF)\n";
        cout << "4. Priority (Non Preemptive)\n";
        cout << "5. Priority (Preemptive)\n";
        cout << "6. Round Robin\n";
        cout << "7. Exit\n";

        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                fcfs(temp, n);
                break;

            case 2:
                sjf_np(temp, n);
                break;

            case 3:
                srtf(temp, n);
                break;

            case 4:
                priority_np(temp, n);
                break;

            case 5:
                priority_p(temp, n);
                break;

            case 6:
                cout << "Enter Time Quantum: ";
                cin >> tq;
                round_robin(temp, n, tq);
                break;

            case 7:
                return 0;

            default:
                cout << "Invalid choice\n";
        }
    }
}