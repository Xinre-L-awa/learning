#include <bits/stdc++.h>
using namespace std;

int dp[2502], pre[2502];

int main() {
    int n, m;
    cin >> n >> m;

    memset(pre, 0, sizeof(pre));
    memset(dp, 0x3f3f3f3f, sizeof(dp));
    for (int i = 1; i <= n; i++) {
        int t; cin >> t;
        pre[i] = pre[i - 1] + t == 1;
    }

    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = i; j >= 1; j--) {
            if (pre[i] - pre[j - 1] == i - j + 1 || pre[i] - pre[j - 1] == 0 || abs((i - j + 1) - 2 * (pre[i] - pre[j - 1])) <= m) 
                dp[i] = min(dp[i], dp[j - 1] + 1);
        }
    }

    cout << dp[n];

    return 0;
}