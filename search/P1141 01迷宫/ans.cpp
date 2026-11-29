#include <bits/stdc++.h>
using namespace std;

int n, m;
int a[1003][1003];
bool vis[1003][1003];
int ans[1003][1003];
int d[4][2] = {
    {0, 1}, {0, -1},
    {-1, 0}, {1, 0}
};

struct node {
    int x, y;
};

void bfs(int x, int y) {
    vis[x][y] = true;
    queue<node> q;
    q.push({x, y});
    int res = 0;
    vector<node> path;
    path.push_back({x, y});

    while (!q.empty()) {
        node p = q.front(); q.pop();
        path.push_back({p.x, p.y});
        res++;
        
        for (int i = 0; i < 4; i++) {
            int xn = p.x + d[i][0], yn = p.y + d[i][1];
            if (!(xn >= 0 && xn < n && yn >= 0 && yn < n)) continue;
            if (vis[xn][yn]) continue;
            if (a[xn][yn] == a[p.x][p.y]) continue;   // 同色不能走，异色就能走
            
            vis[xn][yn] = true;
            q.push({xn, yn});
        }
    }

    for (const node& p : path) {
        ans[p.x][p.y] = res;
    }
}

int main() {
    cin >> n >> m;
    memset(vis, false, sizeof(vis));
    memset(ans, 0, sizeof(ans));
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < n; j++) {
            a[i][j] = s[j] - '0';
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (vis[i][j]) continue;

            bfs(i, j);
        }
    }
    
    
    while (m-- > 0) {
        int i, j;
        cin >> i >> j;
        cout << ans[i - 1][j - 1] << '\n';
    }


    return 0;
}