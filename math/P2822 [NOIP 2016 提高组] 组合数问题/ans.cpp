#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = 1e6 + 5;
ll C[2026][2026];
ll sum[2026][2026];

int main() {
    int t, k;
    cin >> t >> k;

    C[0][0] = 1;
    for (int i = 1; i < 2026; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) {
            C[i][j] = (C[i - 1][j] + C[i - 1][j - 1]) % k;
        }
    }

    for (int i = 0; i < 2026; i++) {
        for (int j = 0; j < 2026; j++) {
            if (j > i) {
                sum[i][j] = sum[i][j - 1];
                continue;
            }

            if (i > 0 && j > 0) {
                sum[i][j] = (sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1]) % k;
            } else if (i > 0) {
                sum[i][j] = sum[i - 1][j];
            } else if (j > 0) {
                sum[i][j] = sum[i][j - 1];
            }

            if (C[i][j] == 0) {
                sum[i][j]++;
            }
        }
    }

    while (t--) {
        int n, m;
        cin >> n >> m;
        // 注意 j 的范围不能超过 i
        m = min(m, n);
        cout << sum[n][m] << "\n";
    }


    return 0;
}