#include <bits/stdc++.h>
using namespace std;

const int MAXB = 1000;
int d[MAXB + 1];

void bfs() {
    queue<int> q;
    q.push(1);
    d[1] = 0;

    while (!q.empty()) {
        int cur = q.front(); q.pop();

        for (int x = 1; x <= cur; x++) {
            int nxt = cur + cur / x;

            if (nxt <= MAXB && (d[nxt] == -1 || d[nxt] > d[cur] + 1)) {
                d[nxt] = d[cur] + 1;
                q.push(nxt);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    memset(d, -1, sizeof(d));
    bfs();

    int t; cin >> t;
    while (t-- > 0) {
        int n, k;
        cin >> n >> k;

        vector<int> b(n), c(n);
        for (int i = 0; i < n; i++) cin >> b[i];
        for (int i = 0; i < n; i++) cin >> c[i];

        vector<int> dp(k + 1, 0);
        for (int i = 0; i < n; i++) {
            if (d[b[i]] == -1) continue;

            int cost = d[b[i]];
            int value = c[i];
            
            for (int j = k; j >= cost; j--) {
                dp[j] = max(dp[j], dp[j - cost] + value);
            }
        }

        cout << dp[k] << '\n';
    }


    return 0;
}