#include <iostream>
using namespace std;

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

    cout << "\nFirst Fit Allocation:\n";
    for (int i = 0; i < n; i++) {
        cout << "Process " << i+1 << " (Size " << processSize[i] << ") -> ";
        if (allocation[i] != -1) cout << "Block " << allocation[i]+1 << "\n";
        else cout << "Not Allocated\n";
    }
}

void bestFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        int bestIdx = -1;
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                if (bestIdx == -1 || blockSize[j] < blockSize[bestIdx])
                    bestIdx = j;
            }
        }
        if (bestIdx != -1) {
            allocation[i] = bestIdx;
            blockSize[bestIdx] -= processSize[i];
        }
    }

    cout << "\nBest Fit Allocation:\n";
    for (int i = 0; i < n; i++) {
        cout << "Process " << i+1 << " (Size " << processSize[i] << ") -> ";
        if (allocation[i] != -1) cout << "Block " << allocation[i]+1 << "\n";
        else cout << "Not Allocated\n";
    }
}

void worstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    for (int i = 0; i < n; i++) allocation[i] = -1;

    for (int i = 0; i < n; i++) {
        int worstIdx = -1;
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                if (worstIdx == -1 || blockSize[j] > blockSize[worstIdx])
                    worstIdx = j;
            }
        }
        if (worstIdx != -1) {
            allocation[i] = worstIdx;
            blockSize[worstIdx] -= processSize[i];
        }
    }

    cout << "\nWorst Fit Allocation:\n";
    for (int i = 0; i < n; i++) {
        cout << "Process " << i+1 << " (Size " << processSize[i] << ") -> ";
        if (allocation[i] != -1) cout << "Block " << allocation[i]+1 << "\n";
        else cout << "Not Allocated\n";
    }
}

int main() {
    int m, n, choice;
    cout << "Enter number of memory blocks: ";
    cin >> m;
    int blockSize[m], originalBlocks[m];
    cout << "Enter sizes of memory blocks:\n";
    for (int i = 0; i < m; i++) {
        cin >> blockSize[i];
        originalBlocks[i] = blockSize[i]; // for reset
    }

    cout << "Enter number of processes: ";
    cin >> n;
    int processSize[n];
    cout << "Enter sizes of processes:\n";
    for (int i = 0; i < n; i++) {
        cin >> processSize[i];
    }

    cout << "\nChoose Allocation Algorithm:\n1. First Fit\n2. Best Fit\n3. Worst Fit\nEnter choice: ";
    cin >> choice;

    switch (choice) {
        case 1: firstFit(blockSize, m, processSize, n); break;
        case 2: bestFit(blockSize, m, processSize, n); break;
        case 3: worstFit(blockSize, m, processSize, n); break;
        default: cout << "Invalid Choice!\n";
    }

    return 0;
}
