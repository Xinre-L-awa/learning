#include <bits/stdc++.h>
using namespace std;

int n, m;
int a[102][102], ans = 0;
bool vis[102][102];
int d[8][2] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1},           {0, 1},
    {1, -1}, {1, 0}, {1, 1}
};

void dfs(int x, int y) {
    a[x][y] = 0;
    vis[x][y] = true;

    for (int i = 0; i < 8; i++) {
        int xn = x + d[i][0], yn = y + d[i][1];
        if (vis[xn][yn]) continue;
        if (xn >= 0 && xn < n && yn >= 0 && yn < m && a[xn][yn] == 1) {
            dfs(xn, yn);
        }
    }
}

int main() {
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) {
            a[i][j] = s[j] == 'W' ? 1 : 0;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (vis[i][j]) continue;
            if (a[i][j] == 1) {
                ans++;
                dfs(i, j);
            }
        }
    }

    cout << ans;

    return 0;
}