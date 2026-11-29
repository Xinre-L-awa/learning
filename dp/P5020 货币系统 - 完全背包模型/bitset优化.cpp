#include <bits/stdc++.h>
#include <bitset>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while (t-- > 0)
    {
        int n; cin >> n;
        vector<int> a(n);
        for (auto& i : a) cin >> i;
        sort(a.begin(), a.end());

        bitset<25001> dp;
        dp.reset();
        dp[0] = 1;
        int ans = 0;
        for (auto v : a) {
            if (dp[v]) continue;
            ans++;
            for (int j = v; j <= a[n - 1]; j <<= 1) {
                dp |= dp << j;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}