#include <iostream>
#include <climits>
using namespace std;

int firstFit(int blockSize[], int m, int request) {
    for (int i = 0; i < m; i++) {
        if (blockSize[i] >= request) {
            blockSize[i] -= request;
            return i;
        }
    }
    return -1;
}

int bestFit(int blockSize[], int m, int request) {
    int bestIdx = -1;
    int minRemain = INT_MAX;

    for (int i = 0; i < m; i++) {
        if (blockSize[i] >= request) {
            int remain = blockSize[i] - request;
            if (remain < minRemain) {
                minRemain = remain;
                bestIdx = i;
            }
        }
    }

    if (bestIdx != -1)
        blockSize[bestIdx] -= request;

    return bestIdx;
}

int worstFit(int blockSize[], int m, int request) {
    int worstIdx = -1;
    int maxRemain = INT_MIN;

    for (int i = 0; i < m; i++) {
        if (blockSize[i] >= request) {
            int remain = blockSize[i] - request;
            if (remain > maxRemain) {
                maxRemain = remain;
                worstIdx = i;
            }
        }
    }

    if (worstIdx != -1)
        blockSize[worstIdx] -= request;

    return worstIdx;
}

void printMemory(int blockSize[], int m) {
    cout << "\nCurrent Memory Blocks: ";
    for (int i = 0; i < m; i++) {
        cout << blockSize[i] << " ";
    }
    cout << endl;
}

int main() {
    int blockSize[] = {100, 500, 200, 300, 600};
    int m = sizeof(blockSize) / sizeof(blockSize[0]);

    int choice, request;

    cout << "Choose allocation strategy:\n";
    cout << "1. First Fit\n2. Best Fit\n3. Worst Fit\n";
    cin >> choice;

    cout << "Enter memory size to allocate: ";
    cin >> request;

    int allocatedBlock = -1;

    if (choice == 1)
        allocatedBlock = firstFit(blockSize, m, request);

    else if (choice == 2)
        allocatedBlock = bestFit(blockSize, m, request);

    else if (choice == 3)
        allocatedBlock = worstFit(blockSize, m, request);

    if (allocatedBlock != -1)
        cout << "\nAllocated in Block: " << allocatedBlock + 1 << endl;
    else
        cout << "\nAllocation Failed: No suitable block found.\n";

    printMemory(blockSize, m);

    return 0;
}
