#include <bits/stdc++.h>
using namespace std;

int m, n, a[101][1002], b[102][1002], cnt[102], k = 0, dp[102][1002];

int main() {
    cin >> m >> n;
    memset(cnt, 0, sizeof(cnt));
    memset(dp, 0, sizeof(dp));
    for (int i = 1; i <= n; i++) {
        int x, y, z;
        cin >> x >> y >> z;

        k = max(z, k);
        a[z][++cnt[z]] = x;
        b[z][cnt[z]] = y;
    }

    dp[0][0] = 0;
    for (int i = 1; i <= k; i++) {
        for (int j = 0; j <= cnt[i]; j++) {
            for (int v = m; v >= a[i][j]; v--) {
                dp[i][v] = max(max(dp[i][v], dp[i - 1][v]), dp[i - 1][v - a[i][j]] + b[i][j]);
            }
        }
    }

    cout << dp[k][m];

    return 0;
}