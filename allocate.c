#include <stdio.h>

#define MAX 50

void copyArray(int source[], int dest[], int n) {
    for(int i = 0; i < n; i++)
        dest[i] = source[i];
}

void firstFit(int blocks[], int original[], int m, int processes[], int n) {
    int allocation[MAX], remaining[MAX];

    for(int i = 0; i < n; i++) {
        allocation[i] = -1;
        remaining[i] = -1;
    }

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(blocks[j] >= processes[i]) {
                allocation[i] = j;
                blocks[j] -= processes[i];
                remaining[i] = blocks[j];
                break;
            }
        }
    }

    printf("\nFirst Fit Allocation:\n");
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            printf("Process %d (%d KB) -> Block %d (%d KB -> %d KB)\n",
                   i+1, processes[i], allocation[i]+1,
                   original[allocation[i]], remaining[i]);
        else
            printf("Process %d (%d KB) -> Not Allocated\n", i+1, processes[i]);
    }
}

void bestFit(int blocks[], int original[], int m, int processes[], int n) {
    int allocation[MAX], remaining[MAX];

    for(int i = 0; i < n; i++) {
        allocation[i] = -1;
        remaining[i] = -1;
    }

    for(int i = 0; i < n; i++) {
        int best = -1;
        for(int j = 0; j < m; j++) {
            if(blocks[j] >= processes[i]) {
                if(best == -1 || blocks[j] < blocks[best])
                    best = j;
            }
        }

        if(best != -1) {
            allocation[i] = best;
            blocks[best] -= processes[i];
            remaining[i] = blocks[best];
        }
    }

    printf("\nBest Fit Allocation:\n");
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            printf("Process %d (%d KB) -> Block %d (%d KB -> %d KB)\n",
                   i+1, processes[i], allocation[i]+1,
                   original[allocation[i]], remaining[i]);
        else
            printf("Process %d (%d KB) -> Not Allocated\n", i+1, processes[i]);
    }
}

void worstFit(int blocks[], int original[], int m, int processes[], int n) {
    int allocation[MAX], remaining[MAX];

    for(int i = 0; i < n; i++) {
        allocation[i] = -1;
        remaining[i] = -1;
    }

    for(int i = 0; i < n; i++) {
        int worst = -1;
        for(int j = 0; j < m; j++) {
            if(blocks[j] >= processes[i]) {
                if(worst == -1 || blocks[j] > blocks[worst])
                    worst = j;
            }
        }

        if(worst != -1) {
            allocation[i] = worst;
            blocks[worst] -= processes[i];
            remaining[i] = blocks[worst];
        }
    }

    printf("\nWorst Fit Allocation:\n");
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            printf("Process %d (%d KB) -> Block %d (%d KB -> %d KB)\n",
                   i+1, processes[i], allocation[i]+1,
                   original[allocation[i]], remaining[i]);
        else
            printf("Process %d (%d KB) -> Not Allocated\n", i+1, processes[i]);
    }
}

void nextFit(int blocks[], int original[], int m, int processes[], int n) {
    int allocation[MAX], remaining[MAX];

    for(int i = 0; i < n; i++) {
        allocation[i] = -1;
        remaining[i] = -1;
    }

    int lastIndex = 0;

    for(int i = 0; i < n; i++) {
        int count = 0;

        while(count < m) {
            if(blocks[lastIndex] >= processes[i]) {
                allocation[i] = lastIndex;
                blocks[lastIndex] -= processes[i];
                remaining[i] = blocks[lastIndex];
                break;
            }
            lastIndex = (lastIndex + 1) % m;
            count++;
        }
    }

    printf("\nNext Fit Allocation:\n");
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            printf("Process %d (%d KB) -> Block %d (%d KB -> %d KB)\n",
                   i+1, processes[i], allocation[i]+1,
                   original[allocation[i]], remaining[i]);
        else
            printf("Process %d (%d KB) -> Not Allocated\n", i+1, processes[i]);
    }
}

int main() {
    int m, n, choice;
    int originalBlocks[MAX], blocks[MAX], processes[MAX];

    printf("Enter number of memory blocks: ");
    scanf("%d", &m);

    printf("Enter sizes of memory blocks:\n");
    for(int i = 0; i < m; i++)
        scanf("%d", &originalBlocks[i]);

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter sizes of processes:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &processes[i]);

    do {
        printf("\n--- Memory Allocation Menu ---\n");
        printf("1. First Fit\n");
        printf("2. Best Fit\n");
        printf("3. Next Fit\n");
        printf("4. Worst Fit\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        copyArray(originalBlocks, blocks, m);

        switch(choice) {
            case 1:
                firstFit(blocks, originalBlocks, m, processes, n);
                break;
            case 2:
                bestFit(blocks, originalBlocks, m, processes, n);
                break;
            case 3:
                nextFit(blocks, originalBlocks, m, processes, n);
                break;
            case 4:
                worstFit(blocks, originalBlocks, m, processes, n);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 5);

    return 0;
}