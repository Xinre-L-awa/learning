#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll dp[10002];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int v, n;
    cin >> v >> n;
    vector<int> a(v);
    for (auto& i : a) cin >> i;

    memset(dp, 0, sizeof(dp));
    dp[0] = 1;
    for (auto i : a) {
        if (i > n) continue;
        for (int j = i; j <= n; j++) {
            dp[j] += dp[j - i];
        }
    }
// dp[i][j] = dp[i - 1][j] + dp[i][j - a[i]]
    cout << dp[n];

    return 0;
}