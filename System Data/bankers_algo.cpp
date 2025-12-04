#include <iostream>
using namespace std;

int main() {
    int n = 5, m = 3;

    int alloc[5][3] = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};

    int maxm[5][3] = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}};

    int avail[3] = {3,3,2};

    int f[5], ans[5], ind = 0;
    int need[5][3];

    for (int i = 0; i < n; i++) {
        f[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = maxm[i][j] - alloc[i][j];
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (f[i] == 0) {
                bool ok = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        ok = false;
                        break;
                    }
                }

                if (ok) {
                    ans[ind++] = i;

                    for (int j = 0; j < m; j++) {
                        avail[j] += alloc[i][j];
                    }

                    f[i] = 1;
                }
            }
        }
    }

    bool safe = true;
    for (int i = 0; i < n; i++) {
        if (f[i] == 0) {
            safe = false;
            cout << "The system is NOT safe";
            break;
        }
    }

    if (safe) {
        cout << "Safe Sequence:\n";
        for (int i = 0; i < n - 1; i++) {
            cout << "P" << ans[i] << " -> ";
        }
        cout << "P" << ans[n - 1];
    }

    return 0;
}
