#include <iostream>

using namespace std;

#define MAX 10

int main() {
    int n, m;
    int alloc[MAX][MAX], max[MAX][MAX], need[MAX][MAX];
    int avail[MAX], finish[MAX], safeSeq[MAX];

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    cout << "\nEnter Allocation Matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Maximum Matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            cin >> max[i][j];

    cout << "\nEnter Available Resources:\n";
    for(int i = 0; i < m; i++)
        cin >> avail[i];

    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    cout << "\nNeed Matrix:\n";
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++)
            cout << need[i][j] << " ";
        cout << endl;
    }

    // SAFETY ALGORITHM
    int count = 0;

    for(int i = 0; i < n; i++)
        finish[i] = 0;

    int work[MAX];
    for(int i = 0; i < m; i++)
        work[i] = avail[i];

    while(count < n) {
        int found = 0;

        for(int i = 0; i < n; i++) {
            if(!finish[i]) {
                int canAllocate = 1;

                for(int j = 0; j < m; j++) {
                    if(need[i][j] > work[j]) {
                        canAllocate = 0;
                        break;
                    }
                }

                if(canAllocate) {
                    cout << "\nProcess P" << i << " is executing\n";

                    cout << "Resources released: ";
                    for(int j = 0; j < m; j++) {
                        cout << alloc[i][j] << " ";
                    }
                    cout << endl;

                    for(int j = 0; j < m; j++)
                        work[j] += alloc[i][j];

                    cout << "Updated: ";
                    for(int j = 0; j < m; j++) {
                        cout << work[j] << " ";
                    }
                    cout << endl;

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(!found) {
            cout << "\nSystem is NOT in a safe state!\n";

            cout << "Processes that couldn't finish: ";
            for(int k = 0; k < n; k++) {
                if(!finish[k]) {
                    cout << "P" << k << " ";
                }
            }
            cout << endl;
            return 0;
        }
    }

    cout << "\nSystem is in SAFE state.\nSafe sequence: ";
    for(int i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";
    cout << endl;

    // RESOURCE REQUEST
    int process;
    int request[MAX];

    cout << "\nEnter process number making request: ";
    cin >> process;

    cout << "Enter request for each resource:\n";
    for(int i = 0; i < m; i++)
        cin >> request[i];

    for(int i = 0; i < m; i++) {
        if(request[i] > need[process][i]) {
            cout << "\nError: Request exceeds maximum need!\n";
            return 0;
        }
    }

    for(int i = 0; i < m; i++) {
        if(request[i] > avail[i]) {
            cout << "\nResources not available. Process must wait.\n";
            return 0;
        }
    }

    for(int i = 0; i < m; i++) {
        avail[i] -= request[i];
        alloc[process][i] += request[i];
        need[process][i] -= request[i];
    }

    count = 0;
    for(int i = 0; i < n; i++)
        finish[i] = 0;

    for(int i = 0; i < m; i++)
        work[i] = avail[i];

    while(count < n) {
        int found = 0;

        for(int i = 0; i < n; i++) {
            if(!finish[i]) {
                int canAllocate = 1;

                for(int j = 0; j < m; j++) {
                    if(need[i][j] > work[j]) {
                        canAllocate = 0;
                        break;
                    }
                }

                if(canAllocate) {
                    for(int j = 0; j < m; j++)
                        work[j] += alloc[i][j];

                    finish[i] = 1;
                    found = 1;
                    count++;
                }
            }
        }

        if(!found) {
            cout << "\nRequest DENIED (unsafe state)\n";
            return 0;
        }
    }

    cout << "\nRequest GRANTED (system remains safe)\n";

    return 0;
}