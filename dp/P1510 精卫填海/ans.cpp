#include <bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3f;
int V, n, c, v[10005], w[10004], dp[10004];

int main() {
    cin >> V >> n >> c;
    
    memset(dp, INF, sizeof(dp));
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        cin >> v[i] >> w[i];
        for (int j = V; j >= 0; j--) {
            if (dp[j] == INF) continue; 
            int nj = min(V, j + v[i]);
            dp[nj] = min(dp[nj], dp[j] + w[i]);
        }
    }

    if (dp[V] > c) 
        cout << "Impossible";
    else
        cout << c - dp[V];
    
    return 0;
}