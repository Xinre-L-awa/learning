#include <bits/stdc++.h>
using namespace std;

int n, w[102], s = 0;


int main() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> w[i];
        s += w[i];
    }

    int cur = 0;
    vector<bool> dp(s + 1, false), ndp(s + 1, false);
    dp[0] = true;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= cur; j++)
            ndp[j] = dp[j];

        for (int j = 0; j <= cur; j++) {
            if (!dp[j]) continue;
            ndp[abs(j - w[i])] = true;
            ndp[j + w[i]] = true;
        }

        cur += w[i];
        dp.swap(ndp);
        fill(ndp.begin(), ndp.end(), false);  // 清空，供下一轮使用
    }

    int ans = 0;
    for (int i = 1; i <= s; i++) 
        if (dp[i]) ans++;

    cout << ans;

    return 0;
}