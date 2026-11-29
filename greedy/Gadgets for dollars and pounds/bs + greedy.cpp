#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Gadget {
    int id;
    ll cost; // 原价
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    ll s;
    cin >> n >> m >> k >> s;

    vector<ll> a(n), b(n);
    for (ll &x : a) cin >> x;
    for (ll &x : b) cin >> x;

    // bestA[i]: 前 i 天中美元汇率最低的那一天
    // bestB[i]: 前 i 天中英镑汇率最低的那一天
    vector<int> bestA(n), bestB(n);
    bestA[0] = 0;
    bestB[0] = 0;

    for (int i = 1; i < n; ++i) {
        bestA[i] = (a[i] < a[bestA[i - 1]]) ? i : bestA[i - 1];
        bestB[i] = (b[i] < b[bestB[i - 1]]) ? i : bestB[i - 1];
    }

    vector<Gadget> dollar, pound;

    for (int i = 1; i <= m; ++i) {
        int t;
        ll c;
        cin >> t >> c;

        if (t == 1) {
            dollar.push_back({i, c});
        } else {
            pound.push_back({i, c});
        }
    }

    auto cmp = [](const Gadget &x, const Gadget &y) {
        return x.cost < y.cost;
    };

    sort(dollar.begin(), dollar.end(), cmp);
    sort(pound.begin(), pound.end(), cmp);

    const ll INF = (1LL << 62);

    // 判断前 day 天能否买到 k 个 gadget
    auto can = [&](int day) -> bool {
        ll rateDollar = a[bestA[day]];
        ll ratePound = b[bestB[day]];

        int i = 0, j = 0;
        ll sum = 0;

        for (int cnt = 0; cnt < k; ++cnt) {
            ll costDollar = (i < (int)dollar.size())
                                ? dollar[i].cost * rateDollar
                                : INF;
            ll costPound = (j < (int)pound.size())
                               ? pound[j].cost * ratePound
                               : INF;

            // 合并两个有序数组，取当前最便宜的
            if (costDollar <= costPound) {
                sum += costDollar;
                ++i;
            } else {
                sum += costPound;
                ++j;
            }

            if (sum > s) return false;
        }

        return true;
    };

    // 二分最小可行天数
    int low = 0, high = n - 1;
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (can(mid)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    if (ans == -1) {
        cout << -1 << '\n';
        return 0;
    }

    ll rateDollar = a[bestA[ans]];
    ll ratePound = b[bestB[ans]];

    int buyDayDollar = bestA[ans] + 1;
    int buyDayPound = bestB[ans] + 1;

    int i = 0, j = 0;
    int finishDay = 0;
    vector<pair<int, int>> answer;

    for (int cnt = 0; cnt < k; ++cnt) {
        ll costDollar = (i < (int)dollar.size())
                            ? dollar[i].cost * rateDollar
                            : INF;
        ll costPound = (j < (int)pound.size())
                           ? pound[j].cost * ratePound
                           : INF;

        if (costDollar <= costPound) {
            answer.push_back({dollar[i].id, buyDayDollar});
            finishDay = max(finishDay, buyDayDollar);
            ++i;
        } else {
            answer.push_back({pound[j].id, buyDayPound});
            finishDay = max(finishDay, buyDayPound);
            ++j;
        }
    }

    cout << finishDay << '\n';

    for (auto &p : answer) {
        cout << p.first << ' ' << p.second << '\n';
    }

    return 0;
}