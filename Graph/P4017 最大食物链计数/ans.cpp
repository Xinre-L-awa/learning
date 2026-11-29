#include <bits/stdc++.h>
using namespace std;

const int MOD = 80112002;
int n, m, d[50003], od[50003], q[50003];
vector<int> g[50003];
int dp[50003];

int main() {
    cin >> n >> m;
    memset(d, 0, sizeof(d));
    memset(dp, 0, sizeof(dp));

    for (int i = 1; i <= m; i++) {
        int u, v; cin >> u >> v;
        g[u].push_back(v);
    }

    for (int i = 1; i <= n; i++) {
        for (auto u : g[i]) {
            d[u]++;
            od[i]++;
        }
    }

    int l = 0, r = 0;
    for (int i = 1; i <= n; i++) {
        if (d[i] == 0) {
            q[r++] = i;
            dp[i] = 1;
        }
    }

    int ans = 0;
    // 数组模拟队列, BFS遍历
    while (l < r) {
        int cur = q[l++];
        // cout << cur << ' ';
        for (auto u : g[cur]) {
            dp[u] = (dp[u] + dp[cur]) % MOD;
            if (--d[u] == 0) {
                q[r++] = u;
            }
        }
    }
    
    for (int i = 1; i <= n; i++) {
        if (od[i] == 0) {
            ans = (ans + dp[i]) % MOD;
        }
    }

    cout << ans << '\n';

    return 0;
}