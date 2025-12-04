#include <iostream>
#include <string>
using namespace std;


struct Process {
    int id;
    int at;
    int bt;
};

int main() {
    int n = 4;
    int q;

    cout << "Enter Time Quantum: ";
    cin >> q;

    Process p[n] = { {1,0,5}, {2,0,4}, {3,0,2}, {4,0,1} };

    int original_bt[n];
    for (int i = 0; i < n; i++) {
        original_bt[i] = p[i].bt;
    }

    int wait[n] = {0};
    int tat[n] = {0};
    int completion[n] = {0};

    int time = 0;
    string order = "";

    int finish = 0;

    while (!finish) {
        finish = 1;

        for (int i = 0; i < n; i++) {

            if (p[i].bt > 0) {
                finish = 0;
                
                order += "P" + to_string(p[i].id) + " >> ";

                if (p[i].bt >= q) {
                    p[i].bt -= q;
                    time += q;
                } else {
                    time += p[i].bt;
                    p[i].bt = 0;
                }
                if (p[i].bt == 0) {
                    completion[i] = time;
                }
            }
        }
    }

    cout << "\nGantt Chart:\n" << order << "\n\n";

    float sumWT = 0, sumTAT = 0;

    cout << "PID\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {

        tat[i] = completion[i] - p[i].at;            
        wait[i] = tat[i] - original_bt[i];

        sumWT += wait[i];
        sumTAT += tat[i];

        cout << p[i].id << "\t" << wait[i] << "\t" << tat[i] << endl;
    }

    cout << "\nAverage Waiting Time = " << sumWT / n;
    cout << "\nAverage Turnaround Time = " << sumTAT / n << endl;

    return 0;
}
