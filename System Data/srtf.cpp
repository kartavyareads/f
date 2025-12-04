#include <iostream>
#include <climits>
using namespace std;

void srtf(int pid[], int burst[], int arrival[], int n) {

    int remaining_time[n];
    int completion[n], tat[n], wt[n];

    char gantt_char[300] = "";
    int gantt_index = 0;

    int time = 0, completed = 0;

    for (int i = 0; i < n; i++) {
        remaining_time[i] = burst[i];
    }

    while (completed < n) {

        int idx = -1;
        int min_burst = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (arrival[i] <= time &&
                remaining_time[i] > 0 &&
                remaining_time[i] < min_burst)
            {
                min_burst = remaining_time[i];
                idx = i;
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        gantt_char[gantt_index++] = 'P';
        gantt_char[gantt_index++] = (char)('0' + pid[idx]);
        gantt_char[gantt_index++] = ' ';

        remaining_time[idx]--;

        if (remaining_time[idx] == 0) {
            completion[idx] = time + 1;
            completed++;
        }

        time++;
    }

    for (int i = 0; i < n; i++) {
        tat[i] = completion[i] - arrival[i];
        wt[i]  = tat[i] - burst[i];
    }

    cout << "\nGantt Chart:\n";
    for (int i = 0; i < gantt_index; i++) {
        cout << gantt_char[i];
    }

    cout << "\n\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++) {
        cout << pid[i]<< "\t"<< arrival[i]<< "\t"<< burst[i]<< "\t"<< completion[i] << "\t"<< tat[i]<< "\t"<< wt[i]<< "\n";
    }
}

int main() {

    int pid[]     = {1, 2, 3, 4};
    int arrival[] = {0, 1, 2, 3};
    int burst[]   = {5, 3, 1, 2};

    int n = 4;

    srtf(pid, burst, arrival, n);

    return 0;
}
