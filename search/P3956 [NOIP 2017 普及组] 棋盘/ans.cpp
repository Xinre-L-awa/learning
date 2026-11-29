#include <bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3f;
const int MAXM = 105;

int board[MAXM][MAXM];
int dist[MAXM][MAXM][2];

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

struct Node {
    int d, x, y, c;

    bool operator>(const Node &other) const {
        return d > other.d;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    memset(board, -1, sizeof(board));
    memset(dist, 0x3f, sizeof(dist));

    for (int i = 1; i <= n; i++) {
        int x, y, c;
        cin >> x >> y >> c;
        board[x][y] = c;
    }

    int startColor = board[1][1];
    dist[1][1][startColor] = 0;

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    pq.push({0, 1, 1, startColor});

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();

        int d = cur.d;
        int x = cur.x;
        int y = cur.y;
        int c = cur.c;

        if (d != dist[x][y][c]) continue;

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 1 || nx > m || ny < 1 || ny > m) continue;

            int targetColor = board[nx][ny];

            if (targetColor != -1) {
                // 走到本来就有颜色的格子
                int cost = (c == targetColor ? 0 : 1);
                int nd = d + cost;

                if (nd < dist[nx][ny][targetColor]) {
                    dist[nx][ny][targetColor] = nd;
                    pq.push({nd, nx, ny, targetColor});
                }
            } else {
                // 目标格子无色，需要使用魔法
                // 如果当前格子原本无色，则不能连续使用魔法
                if (board[x][y] == -1) continue;

                // 使用魔法花费 2，变成与当前颜色相同最优
                int nd = d + 2;
                int newColor = c;

                if (nd < dist[nx][ny][newColor]) {
                    dist[nx][ny][newColor] = nd;
                    pq.push({nd, nx, ny, newColor});
                }
            }
        }
    }

    int ans = min(dist[m][m][0], dist[m][m][1]);

    if (ans == INF) cout << -1 << '\n';
    else cout << ans << '\n';

    return 0;
}