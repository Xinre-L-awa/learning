#include <bits/stdc++.h>
using namespace std;

int m, t;
int cost[105], val[105];
int dp[1001];

int main() {
    cin >> t >> m;
    for (int i = 0; i < m; ++i) cin >> cost[i] >> val[i];

    memset(dp, 0, sizeof(dp));
    for (int i = 0; i < m; i++) {
        int c = cost[i], v = val[i];
        for (int j = t; j >= c; j--) {
            dp[j] = max(dp[j], dp[j - c] + v);
        }
    }

    cout << dp[t];
    
    return 0;
}