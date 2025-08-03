#include <iostream>
using namespace std;

struct Process {
    int pid, arrival, burst, completion, turnaround, waiting;
};

int main() {
    cout << "Enter the number of processes: ";
    int n; cin >> n;

    Process p[100];

    cout << "Enter arrival times: ";
    for (int i = 0; i < n; ++i) {
        p[i].pid = i + 1;
        cin >> p[i].arrival;
    }

    cout << "Enter burst times: ";
    for (int i = 0; i < n; ++i) {
        cin >> p[i].burst;
    }

    // Sort by arrival time
    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (p[i].arrival > p[j].arrival) {
                swap(p[i], p[j]);
            }
        }
    }

    int currentTime = 0;
    double totalTAT = 0, totalWT = 0;

    for (int i = 0; i < n; ++i) {
        if (currentTime < p[i].arrival) {
            currentTime = p[i].arrival; // CPU idle
        }
        p[i].completion = currentTime + p[i].burst;
        currentTime = p[i].completion;

        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;

        totalTAT += p[i].turnaround;
        totalWT += p[i].waiting;
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; ++i) {
        cout << p[i].pid << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << p[i].completion << "\t" << p[i].turnaround << "\t" << p[i].waiting << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Turnaround Time: " << totalTAT / n << endl;
    cout << "Average Waiting Time: " << totalWT / n << endl;

    return 0;
}