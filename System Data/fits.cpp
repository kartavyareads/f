#include <iostream>
#include <climits>
using namespace std;

void printAllocation(int processSize[], int allocation[], int n) {
    cout << "\nProcess No.\tProcess Size\tBlock No.\n";
    for (int i = 0; i < n; i++) {
        cout << " " << i + 1 << "\t\t" << processSize[i] << "\t\t";
        if (allocation[i] != -1)
            cout << allocation[i] + 1;
        else
            cout << "Not Allocated";
        cout << endl;
    }
}

void firstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                allocation[i] = j;
                blockSize[j] -= processSize[i];
                break;
            }
        }
    }

    printAllocation(processSize, allocation, n);
}

void bestFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        int bestIdx = -1;
        int minRem = INT_MAX;

        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                int rem = blockSize[j] - processSize[i];
                if (rem < minRem) {
                    minRem = rem;
                    bestIdx = j;
                }
            }
        }

        if (bestIdx != -1) {
            allocation[i] = bestIdx;
            blockSize[bestIdx] -= processSize[i];
        }
    }

    printAllocation(processSize, allocation, n);
}

void worstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        int worstIdx = -1;
        int maxRem = INT_MIN;

        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                int rem = blockSize[j] - processSize[i];
                if (rem > maxRem) {
                    maxRem = rem;
                    worstIdx = j;
                }
            }
        }

        if (worstIdx != -1) {
            allocation[i] = worstIdx;
            blockSize[worstIdx] -= processSize[i];
        }
    }

    printAllocation(processSize, allocation, n);
}

int main() {
    int blockSize[] = {100, 500, 200, 300, 600};
    int processSize[] = {212, 417, 112, 426};

    int m = sizeof(blockSize) / sizeof(blockSize[0]);
    int n = sizeof(processSize) / sizeof(processSize[0]);

    int blocksFirst[5], blocksBest[5], blocksWorst[5];

    for (int i = 0; i < m; i++) {
        blocksFirst[i] = blockSize[i];
        blocksBest[i]  = blockSize[i];
        blocksWorst[i] = blockSize[i];
    }

    cout << "---------- FIRST FIT ----------";
    firstFit(blocksFirst, m, processSize, n);

    cout << "\n---------- BEST FIT ----------";
    bestFit(blocksBest, m, processSize, n);

    cout << "\n---------- WORST FIT ----------";
    worstFit(blocksWorst, m, processSize, n);

    return 0;
}
