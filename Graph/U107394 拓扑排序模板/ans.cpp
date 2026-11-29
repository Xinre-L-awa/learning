#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005; // 数组要开到 10^5 + 5

int n, m;
int d[MAXN];   
vector<int> g[MAXN];
vector<int> ans; // 存答案

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    
    for (int i = 1; i <= m; i++) {
        int u, v; 
        cin >> u >> v;
        g[u].push_back(v);
        d[v]++;
    }

    priority_queue<int, vector<int>, greater<int>> q;
    for (int i = 1; i <= n; i++) {
        if (d[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.top(); 
        q.pop();
        ans.push_back(u);
        
        for (auto v : g[u]) {
            if (--d[v] == 0) {
                q.push(v); 
            }
        }
    }

    // 输出结果
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " \n"[i == ans.size() - 1];
    }

    return 0;
}