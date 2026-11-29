#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while (t-- > 0)
    {
        int n; cin >> n;
        vector<int> a(n);
        for (auto& i : a) cin >> i;
        sort(a.begin(), a.end());            // ← 只改这里

        int mx = a.back();
        vector<char> dp(mx + 1, 0);          // 顺手：char 比 vector<bool> 快
        dp[0] = 1;
        int ans = 0;
        for (auto v : a) {
            if (dp[v]) continue;
            ans++;
            for (int j = v; j <= mx; j++)
                if (dp[j - v]) dp[j] = 1;    // 等价 dp[j] |= dp[j-v]
        }

        cout << ans << '\n';
    }
    
    return 0;
}