#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10005;
vector<int> g[MAXN];
int w[MAXN];     // 任务耗时
int d[MAXN];     // 入度
int dp[MAXN];    // 到达该任务的最长时间

int main() {
    int n;
    cin >> n;
    
    for (int i = 1; i <= n; i++) {
        int u, len, pre;
        cin >> u >> len;
        w[u] = len;
        
        while (cin >> pre && pre != 0) {
            g[pre].push_back(u); // pre -> u
            d[u]++;
        }
    }
    
    queue<int> q;
    int ans = 0;
    
    // 入度为 0 的点，其最早完成时间就是它本身的耗时
    for (int i = 1; i <= n; i++) {
        if (d[i] == 0) {
            q.push(i);
            dp[i] = w[i];
            ans = max(ans, dp[i]);
        }
    }
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        for (auto v : g[u]) {
            // 状态转移：v 的最早完成时间 = max(前置的最早完成时间) + v 自身的耗时
            dp[v] = max(dp[v], dp[u] + w[v]);
            
            if (--d[v] == 0) {
                q.push(v);
                ans = max(ans, dp[v]); // 更新全局答案
            }
        }
    }
    
    cout << ans << "\n";
    return 0;
}