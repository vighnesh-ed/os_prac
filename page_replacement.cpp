#include <iostream>
using namespace std;

// Display current frame state
void displayFrames(int frames[], int size) {
    for (int i = 0; i < size; i++) {
        if (frames[i] == -1)
            cout << "- ";
        else
            cout << frames[i] << " ";
    }
}

// ---------------- FIFO ----------------
void runFIFO(int ref[], int n, int capacity, int &faults, int &hits) {
    int frames[capacity];

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    int index = 0;
    faults = hits = 0;

    cout << "\n--- FIFO ---\n";
    cout << "Page\tFrames\tStatus\n";

    for (int i = 0; i < n; i++) {
        bool hit = false;

        for (int j = 0; j < capacity; j++) {
            if (frames[j] == ref[i]) {
                hit = true;
                hits++;
                break;
            }
        }

        if (!hit) {
            frames[index] = ref[i];
            index = (index + 1) % capacity;
            faults++;
        }

        cout << ref[i] << "\t";
        displayFrames(frames, capacity);
        cout << (hit ? "H" : "F") << endl;
    }

    cout << "Faults: " << faults << "\nHits: " << hits << endl;
    cout << "Fault Rate: " << (float)faults / capacity << endl;
}

// ---------------- LRU ----------------
void runLRU(int ref[], int n, int capacity, int &faults, int &hits) {
    int frames[capacity], lastUsed[capacity];

    for (int i = 0; i < capacity; i++) {
        frames[i] = -1;
        lastUsed[i] = 0;
    }

    int timer = 0;
    faults = hits = 0;

    cout << "\n--- LRU ---\n";
    cout << "Page\tFrames\tStatus\n";

    for (int i = 0; i < n; i++) {
        bool hit = false;

        for (int j = 0; j < capacity; j++) {
            if (frames[j] == ref[i]) {
                hit = true;
                hits++;
                lastUsed[j] = timer++;
                break;
            }
        }

        if (!hit) {
            faults++;

            int emptyIndex = -1;
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    emptyIndex = j;
                    break;
                }
            }

            if (emptyIndex != -1) {
                frames[emptyIndex] = ref[i];
                lastUsed[emptyIndex] = timer++;
            } else {
                int lruIndex = 0;
                for (int j = 1; j < capacity; j++) {
                    if (lastUsed[j] < lastUsed[lruIndex])
                        lruIndex = j;
                }

                frames[lruIndex] = ref[i];
                lastUsed[lruIndex] = timer++;
            }
        }

        cout << ref[i] << "\t";
        displayFrames(frames, capacity);
        cout << (hit ? "H" : "F") << endl;
    }

    cout << "Faults: " << faults << "\nHits: " << hits << endl;
    cout << "Fault Rate: " << (float)faults / capacity << endl;
}

// ---------------- OPTIMAL ----------------
void runOptimal(int ref[], int n, int capacity, int &faults, int &hits) {
    int frames[capacity];

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    faults = hits = 0;

    cout << "\n--- OPTIMAL ---\n";
    cout << "Page\tFrames\tStatus\n";

    for (int i = 0; i < n; i++) {
        bool hit = false;

        for (int j = 0; j < capacity; j++) {
            if (frames[j] == ref[i]) {
                hit = true;
                hits++;
                break;
            }
        }

        if (!hit) {
            faults++;

            int emptyIndex = -1;
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    emptyIndex = j;
                    break;
                }
            }

            if (emptyIndex != -1) {
                frames[emptyIndex] = ref[i];
            } else {
                int replaceIndex = -1, farthest = i;

                for (int j = 0; j < capacity; j++) {
                    int k;
                    for (k = i + 1; k < n; k++) {
                        if (frames[j] == ref[k])
                            break;
                    }

                    if (k == n) {
                        replaceIndex = j;
                        break;
                    }

                    if (k > farthest) {
                        farthest = k;
                        replaceIndex = j;
                    }
                }

                if (replaceIndex == -1)
                    replaceIndex = 0;

                frames[replaceIndex] = ref[i];
            }
        }

        cout << ref[i] << "\t";
        displayFrames(frames, capacity);
        cout << (hit ? "H" : "F") << endl;
    }

    cout << "Faults: " << faults << "\nHits: " << hits << endl;
    cout << "Fault Rate: " << (float)faults / capacity << endl;
}

// ---------------- COMPARISON ----------------
void compareAll(int ref[], int n, int capacity) {
    int f1, h1, f2, h2, f3, h3;

    runFIFO(ref, n, capacity, f1, h1);
    runLRU(ref, n, capacity, f2, h2);
    runOptimal(ref, n, capacity, f3, h3);

    cout << "\n=== SUMMARY ===\n";
    cout << "Algo\tFaults\tHits\n";
    cout << "FIFO\t" << f1 << "\t" << h1 << endl;
    cout << "LRU\t" << f2 << "\t" << h2 << endl;
    cout << "OPT\t" << f3 << "\t" << h3 << endl;
}

// ---------------- MAIN ----------------
int main() {
    int n, capacity;

    cout << "Enter number of pages: ";
    cin >> n;

    int ref[n];
    cout << "Enter reference string: ";
    for (int i = 0; i < n; i++)
        cin >> ref[i];

    cout << "Enter frame size: ";
    cin >> capacity;

    int choice;

    do {
        cout << "\n1. FIFO\n2. LRU\n3. Optimal\n4. Compare\n0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        int f, h;

        switch (choice) {
            case 1: runFIFO(ref, n, capacity, f, h); break;
            case 2: runLRU(ref, n, capacity, f, h); break;
            case 3: runOptimal(ref, n, capacity, f, h); break;
            case 4: compareAll(ref, n, capacity); break;
            case 0: break;
            default: cout << "Invalid option\n";
        }

    } while (choice != 0);

    return 0;
}