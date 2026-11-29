#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> g1(n + 1, vector<int>(n + 1, 0));
    vector<vector<int>> g2(n + 1);
    vector<int> d(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        // 如果需要去重，加这一行判断
        if (g1[u][v]) continue;

        g1[u][v] = g1[v][u] = 1;
        g2[u].push_back(v);
        g2[v].push_back(u);

        if (u != v) {
            d[u]++;
            d[v]++;
        } else {
            d[u] += 2;  // 自环按图论惯例算 2 度
            // 如果题目要求自环只算 1 度，改成 d[u] += 1;
        }
    }

    // 邻接矩阵
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            cout << g1[i][j] << ' ';
        cout << '\n';
    }

    // 邻接表 + 度数
    for (int i = 1; i <= n; i++) {
        cout << d[i];

        if (!g2[i].empty()) {
            cout << ' ';
            sort(g2[i].begin(), g2[i].end());
            for (int v : g2[i]) cout << v << ' ';
        }

        cout << '\n';
    }

    return 0;
}