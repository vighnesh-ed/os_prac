#include <stdio.h>

#define MAX 10

int main() {
    int n, m;
    int alloc[MAX][MAX], max[MAX][MAX], need[MAX][MAX];
    int avail[MAX], finish[MAX], safeSeq[MAX];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &m);

    printf("\nEnter Allocation Matrix:\n");
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    printf("\nEnter Maximum Matrix:\n");
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    printf("\nEnter Available Resources:\n");
    for(int i = 0; i < m; i++)
        scanf("%d", &avail[i]);

    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    printf("\nNeed Matrix:\n");
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }

    //SAFETY ALGORITHM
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
                    printf("\nProcess P%d is executing\n", i);

                    printf("REsources released: ");
                    for(int j = 0; j<m; j++){
                        printf("%d", alloc[i][j]);
                    }
                    printf("\n");

                    for(int j = 0; j < m; j++)
                        work[j] += alloc[i][j];

                    printf("Updated: ");
                    for(int j = 0; j<m; j++) {
                        printf("%d ", work[j]);
                    }
                    printf("\n");

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(!found) {
            printf("\nSystem is NOT in a safe state!\n");

            printf("Processes that couln't finish: ");
            for(int k = 0; k<n; k++) {
                if(!finish[k]) {
                    printf("P%d", k);
                }
            }
            printf("\n");
            return 0;
        }
    }

    printf("\nSystem is in SAFE state.\nSafe sequence: ");
    for(int i = 0; i < n; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");

    //RESOURCE REQUEST
    int process;
    int request[MAX];

    printf("\nEnter process number making request: ");
    scanf("%d", &process);

    printf("Enter request for each resource:\n");
    for(int i = 0; i < m; i++)
        scanf("%d", &request[i]);

    for(int i = 0; i < m; i++) {
        if(request[i] > need[process][i]) {
            printf("\nError: Request exceeds maximum need!\n");
            return 0;
        }
    }

    for(int i = 0; i < m; i++) {
        if(request[i] > avail[i]) {
            printf("\nResources not available. Process must wait.\n");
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
            printf("\nRequest DENIED (unsafe state)\n");
            return 0;
        }
    }

    printf("\nRequest GRANTED (system remains safe)\n");

    return 0;
}