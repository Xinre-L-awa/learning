#include <bits/stdc++.h>
using namespace std;

struct node {
    int x, y;
};

const int MAXN = 1005;

int a[MAXN][MAXN];
bool vis[MAXN][MAXN];      // 是否已经入队
bool doneCell[MAXN][MAXN]; // 是否已经属于某艘确认的船

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c;
    cin >> r >> c;

    for (int i = 1; i <= r; ++i) {
        string s;
        cin >> s;
        for (int j = 1; j <= c; ++j) {
            if (s[j - 1] == '#') a[i][j] = 1;
        }
    }

    queue<node> q;

    auto add = [&](int x, int y) {
        if (x < 1 || x > r || y < 1 || y > c) return;
        if (vis[x][y]) return;
        vis[x][y] = true;
        q.push({x, y});
    };

    add(1, 1);

    bool flag = true;
    int ans = 0;

    while (!q.empty() && flag) {
        node p = q.front();
        q.pop();

        int x = p.x;
        int y = p.y;

        // 这个格子已经被算进前面的船了
        if (doneCell[x][y]) continue;

        // 水：继续向右、向下搜索
        if (a[x][y] == 0) {
            add(x + 1, y);
            add(x, y + 1);
            continue;
        }

        // 找到当前船的左上角
        int top = x, leftCol = y;

        while (top > 1 && a[top - 1][y] == 1) {
            --top;
        }
        while (leftCol > 1 && a[top][leftCol - 1] == 1) {
            --leftCol;
        }

        // 从左上角向下、向右扩出矩形
        int bottom = top, rightCol = leftCol;

        while (bottom + 1 <= r && a[bottom + 1][leftCol] == 1) ++bottom;
        while (rightCol + 1 <= c && a[top][rightCol + 1] == 1) ++rightCol;

        // 检查矩形内部是否全是 #
        for (int i = top; i <= bottom && flag; ++i) {
            for (int j = leftCol; j <= rightCol; ++j) {
                if (a[i][j] == 0) {
                    flag = false;
                    break;
                }
            }
        }

        if (!flag) break;

        // 检查矩形上下两侧是否还有 #
        for (int j = leftCol; j <= rightCol && flag; ++j) {
            if (a[top - 1][j] == 1 || a[bottom + 1][j] == 1) {
                flag = false;
            }
        }

        // 检查矩形左右两侧是否还有 #
        for (int i = top; i <= bottom && flag; ++i) {
            if (a[i][leftCol - 1] == 1 || a[i][rightCol + 1] == 1) {
                flag = false;
            }
        }

        if (!flag) break;

        // 标记整艘船
        for (int i = top; i <= bottom; ++i) {
            for (int j = leftCol; j <= rightCol; ++j) {
                doneCell[i][j] = true;
                vis[i][j] = true;
            }
        }

        ++ans;

        // 只把矩形下方、右方、右下角入队
        for (int j = leftCol; j <= rightCol; ++j) {
            add(bottom + 1, j);
        }

        for (int i = top; i <= bottom; ++i) {
            add(i, rightCol + 1);
        }

        add(bottom + 1, rightCol + 1);
    }

    if (flag) {
        cout << "There are " << ans << " ships.\n";
    } else {
        cout << "Bad placement.\n";
    }

    return 0;
}