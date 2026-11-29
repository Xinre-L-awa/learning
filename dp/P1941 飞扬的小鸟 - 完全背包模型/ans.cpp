#include <bits/stdc++.h>
using namespace std;

const int N = 10005, M = 1005, INF = 0x3f3f3f3f;

int x[N], y[N];
int lo[N], hi[N];        // 位置 i 的合法高度：lo[i] < j < hi[i]
int f[2][M];             // 只留两行：f[pre] 是上一层，f[cur] 是这一层

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);

    for (int i = 0; i < n; ++i) scanf("%d %d", &x[i], &y[i]);

    for (int i = 0; i <= n; ++i) { lo[i] = 0; hi[i] = m + 1; }
    for (int i = 0; i < k; ++i) {
        int p, l, h;
        scanf("%d %d %d", &p, &l, &h);
        lo[p] = l; hi[p] = h;
    }

    int pre = 0, cur = 1;

    // 第 0 层：任意高度都可达，花费 0
    for (int j = 0; j <= m; ++j) f[pre][j] = INF;
    for (int j = 1; j <= m; ++j)
        if (j > lo[0] && j < hi[0]) f[pre][j] = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) f[cur][j] = INF;   // 清空本层

        // 枚举上一层的每个高度，把三种走法都试一遍
        for (int j = 1; j <= m; ++j) {
            if (f[pre][j] == INF) continue;             // 这个高度到不了

            // 走法 1：不点击，下降 y
            int nj = j - y[i-1];
            if (nj >= 1) f[cur][nj] = min(f[cur][nj], f[pre][j]);

            // 走法 2：点击 t 次，t = 1,2,3,...
            int h = j;
            for (int t = 1; ; ++t) {
                h += x[i-1];
                if (h >= m) {                            // 顶到天花板 m
                    f[cur][m] = min(f[cur][m], f[pre][j] + t);
                    break;
                }
                f[cur][h] = min(f[cur][h], f[pre][j] + t);
            }
        }

        // 本层转移全做完，再清掉管道外的位置
        for (int j = 1; j <= m; ++j)
            if (j <= lo[i] || j >= hi[i]) f[cur][j] = INF;

        // 这一层全灭 -> 走不到位置 i
        bool ok = false;
        for (int j = 1; j <= m; ++j)
            if (f[cur][j] < INF) { ok = true; break; }

        if (!ok) {
            int cnt = 0;
            for (int p = 1; p < i; ++p)      // 已经通过的管道：p <= i-1
                if (hi[p] <= m) ++cnt;
            printf("0\n%d\n", cnt);
            return 0;
        }

        swap(pre, cur);      // 这一层变成下一层的“上一层”
    }

    int ans = INF;
    for (int j = 1; j <= m; ++j) ans = min(ans, f[pre][j]);
    printf("1\n%d\n", ans);
    return 0;
}