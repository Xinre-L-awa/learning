#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Gadget
{
    int t, idx, d;
    ll cost;
    /* data */
    bool operator<(Gadget other) const {
        return cost < other.cost;
    }
};


int main() {
    ll n, m, k, s;
    cin >> n >> m >> k >> s;
    vector<ll> a(n), b(n);
    vector<int> prea(n), preb(n);
    vector<Gadget> ga, gb;
    for (int i = 0; i < n; i++) {
        int t; cin >> t;
        a[i] = t;
        if (i == 0) prea[i] = 0;
        else prea[i] = a[i] > prea[i - 1] ? prea[i - 1] : i;
    }
    for (int i = 0; i < n; i++) {
        int t; cin >> t;
        b[i] = t;
        if (i == 0) preb[i] = 0;
        else preb[i] = b[i] > preb[i - 1] ? preb[i - 1] : i;
    }

    for (int i = 0; i < m; i++) {
        Gadget g;
        cin >> g.t >> g.cost;
        g.idx = i + 1;
        if (g.t == 1) ga.push_back(g);
        else gb.push_back(g);
    }
    int l1 = (int)ga.size(), l2 = m - l1;
    sort(ga.begin(), ga.end(), [](const Gadget& a, const Gadget& b){
        return a.cost < b.cost;
    });
    sort(gb.begin(), gb.end(), [](const Gadget& a, const Gadget& b){
        return a.cost < b.cost;
    });

    int ans = -1;
    vector<Gadget> seq;
    
    int l = 0, r = n - 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        vector<Gadget> ac;
        for (int i = 0; i < l1; i++) {
            Gadget g = ga[i];
            g.t = ga[i].t;
            g.cost = ga[i].cost * a[prea[mid]];
            g.d = mid + 1;
            ac.push_back(g);
        }
        for (int i = 0; i < l2; i++) {
            Gadget g = gb[i];
            g.cost = gb[i].cost * b[preb[mid]];
            g.d = mid + 1;
            ac.push_back(g);
        }
        sort(ac.begin(), ac.end());

        int cnt = 0, d = 0;
        ll sum = 0;
        vector<Gadget> se;
        while (cnt < k && sum < s) {
            auto it = lower_bound(ac.begin(), ac.end(), s - sum);
            if (it == ac.end()) break;

            Gadget g = *it;
            se.push_back(g);
            sum += g.cost;
            cnt++;
            d = max(d, g.d);
        }

        if (cnt == k && (ans != -1 || d < ans)) {
            ans = d;
            seq = se;

            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }

    cout << ans << '\n';
    if (ans != -1) {
        for (auto g : seq) {
            cout << g.idx << ' ' << g.d << '\n';
        }
    }

    return 0;
}