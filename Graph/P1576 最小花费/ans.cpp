#include <bits/stdc++.h>
using namespace std;
using pdi = pair<double, int>;

struct edge {
    int v, w;
};
const int MAXN = 2003;
vector<edge> g[MAXN];
double dis[MAXN];
char vis[MAXN];

int main() {
    int n, m, a, b;
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
            int x, y, z;
            cin >> x >> y >> z;
            g[x].push_back({y, z});
            g[y].push_back({x, z});
        
    }
    cin >> a >> b;

    priority_queue<pdi, vector<pdi>, less<pdi>> pq;
    pq.push({1.0, a});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (vis[u]) continue;
        vis[u] = 1;

        for (auto [v, w] : g[u]) {
            if (dis[v] < d * (1.0 - w * 0.01)) {
                dis[v] = d * (1.0 - w * 0.01);
                pq.push({dis[v], v});
            }
        }
    }

    printf("%.8f", 100.0 / dis[b]);


    return 0;
}