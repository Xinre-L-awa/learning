#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> a(n + 1);
    vector<long long> dp(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    dp[1] = a[1];
    long long ans = dp[1];

    for (int i = 2; i <= n; ++i) {
        dp[i] = max(a[i], dp[i - 1] + a[i]);
        ans = max(ans, dp[i]);
    }

    cout << ans << '\n';

    return 0;
}