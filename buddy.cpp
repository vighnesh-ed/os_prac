#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Block {
    int start;
    int size;
};

vector<Block> freeList;

// next power of 2
int nextPowerOf2(int n) {
    int p = 1;
    while (p < n) p *= 2;
    return p;
}

// sort free list by size (important!)
bool compare(Block a, Block b) {
    return a.size < b.size;
}

void allocate(int request) {
    int reqSize = nextPowerOf2(request);

    sort(freeList.begin(), freeList.end(), compare);

    for (int i = 0; i < freeList.size(); i++) {
        if (freeList[i].size >= reqSize) {

            Block b = freeList[i];
            freeList.erase(freeList.begin() + i);

            // split until exact size
            while (b.size > reqSize) {
                b.size /= 2;

                Block buddy;
                buddy.start = b.start + b.size;
                buddy.size = b.size;

                freeList.push_back(buddy);
            }

            cout << "Allocated " << reqSize 
                 << "K at address " << b.start << endl;
            return;
        }
    }

    cout << "Allocation failed!\n";
}

void display() {
    cout << "\nFree Blocks:\n";
    for (auto b : freeList) {
        cout << "Start: " << b.start 
             << "K, Size: " << b.size << "K\n";
    }
}

int main() {
    int total, choice;

    cout << "Enter total memory (in K): ";
    cin >> total;

    freeList.push_back({0, total});

    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Allocate\n";
        cout << "2. Display Free Blocks\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int req;
                cout << "Enter request (K): ";
                cin >> req;
                allocate(req);
                break;
            }
            case 2:
                display();
                break;
            case 3:
                return 0;
            default:
                cout << "Invalid choice\n";
        }
    }
}