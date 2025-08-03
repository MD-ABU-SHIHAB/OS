#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int pid[100], arrival[100], burst[100], completion[100], turnaround[100], waiting[100];
    bool done[100] = {0};

    cout << "Enter arrival times: ";
    for (int i = 0; i < n; ++i) {
        cin >> arrival[i];
        pid[i] = i + 1;
    }
    cout << "Enter burst times: ";
    for (int i = 0; i < n; ++i) {
        cin >> burst[i];
    }

    int completed = 0, currentTime = 0;
    while (completed < n) {
        int idx = -1, minBT = 1e9;
        for (int i = 0; i < n; ++i) {
            if (!done[i] && arrival[i] <= currentTime) {
                if (burst[i] < minBT) {
                    minBT = burst[i];
                    idx = i;
                }
            }
        }
        if (idx == -1) {
            currentTime++;
            continue;
        }
        waiting[idx] = currentTime - arrival[idx];
        if (waiting[idx] < 0) waiting[idx] = 0;
        currentTime += burst[idx];
        completion[idx] = currentTime;
        turnaround[idx] = completion[idx] - arrival[idx];
        done[idx] = true;
        completed++;
    }

    double totalWT = 0, totalTAT = 0;
    for (int i = 0; i < n; ++i) {
        totalWT += waiting[i];
        totalTAT += turnaround[i];
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; ++i) {
        cout << pid[i] << "\t" << arrival[i] << "\t" << burst[i] << "\t" << completion[i] << "\t" << turnaround[i] << "\t" << waiting[i] << endl;
    }
    cout << "\nAverage Turnaround Time: " << totalTAT/n;
    cout << "\nAverage Waiting Time: " << totalWT/n << endl;
    return 0;
}
