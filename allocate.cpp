#include <iostream>

using namespace std;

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

    cout << "\nFirst Fit Allocation:\n";
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            cout << "Process " << i + 1 << " (" << processes[i] << " KB) -> Block "
                 << allocation[i] + 1 << " (" << original[allocation[i]]
                 << " KB -> " << remaining[i] << " KB)\n";
        else
            cout << "Process " << i + 1 << " (" << processes[i]
                 << " KB) -> Not Allocated\n";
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

    cout << "\nBest Fit Allocation:\n";
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            cout << "Process " << i + 1 << " (" << processes[i] << " KB) -> Block "
                 << allocation[i] + 1 << " (" << original[allocation[i]]
                 << " KB -> " << remaining[i] << " KB)\n";
        else
            cout << "Process " << i + 1 << " (" << processes[i]
                 << " KB) -> Not Allocated\n";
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

    cout << "\nWorst Fit Allocation:\n";
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            cout << "Process " << i + 1 << " (" << processes[i] << " KB) -> Block "
                 << allocation[i] + 1 << " (" << original[allocation[i]]
                 << " KB -> " << remaining[i] << " KB)\n";
        else
            cout << "Process " << i + 1 << " (" << processes[i]
                 << " KB) -> Not Allocated\n";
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

    cout << "\nNext Fit Allocation:\n";
    for(int i = 0; i < n; i++) {
        if(allocation[i] != -1)
            cout << "Process " << i + 1 << " (" << processes[i] << " KB) -> Block "
                 << allocation[i] + 1 << " (" << original[allocation[i]]
                 << " KB -> " << remaining[i] << " KB)\n";
        else
            cout << "Process " << i + 1 << " (" << processes[i]
                 << " KB) -> Not Allocated\n";
    }
}

int main() {
    int m, n, choice;
    int originalBlocks[MAX], blocks[MAX], processes[MAX];

    cout << "Enter number of memory blocks: ";
    cin >> m;

    cout << "Enter sizes of memory blocks:\n";
    for(int i = 0; i < m; i++)
        cin >> originalBlocks[i];

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter sizes of processes:\n";
    for(int i = 0; i < n; i++)
        cin >> processes[i];

    do {
        cout << "\n--- Memory Allocation Menu ---\n";
        cout << "1. First Fit\n";
        cout << "2. Best Fit\n";
        cout << "3. Next Fit\n";
        cout << "4. Worst Fit\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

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
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while(choice != 5);

    return 0;
}