#include <bits/stdc++.h>
using namespace std;

const int MAXB = 1000;
int d[MAXB + 1];

void pre() {
    memset(d, 0x3f3f3f3f, sizeof(d));
    d[1] = 0;
    for (int i = 1; i <= MAXB; i++) {
        if (d[i] == 0x3f3f3f3f) continue;

        for (int x = 1; x <= i; x++) {
            int nxt = i + i / x;
            if (nxt > MAXB) continue; 

            d[nxt] = min(d[nxt], d[i] + 1);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    pre();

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