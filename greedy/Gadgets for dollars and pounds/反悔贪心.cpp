#include <bits/stdc++.h>
using namespace std;

// 用于存储物品信息的结构体
struct Item {
    int id;       // 物品编号
    int type;     // 类型：1为美元，2为英镑
    long long cost; // 物品原价
};

// 用于优先队列（大顶堆）的结构体，记录物品在当前方案下的实际花费
struct BuyItem {
    long long actual_cost; // 实际花费（原价 * 汇率）
    int id;
    int type;
    
    // 大顶堆：按实际花费从大到小排序
    bool operator<(const BuyItem& other) const {
        return actual_cost < other.actual_cost;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, k;
    long long s;
    cin >> n >> m >> k >> s;

    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i]; // 美元汇率
    for (int i = 1; i <= n; i++) cin >> b[i]; // 英镑汇率

    vector<Item> items(m + 1);
    for (int i = 1; i <= m; i++) {
        cin >> items[i].type >> items[i].cost;
        items[i].id = i;
    }

    // 预处理前缀最低汇率及其对应的天数
    vector<long long> min_a(n + 1), min_b(n + 1);
    vector<int> day_a(n + 1), day_b(n + 1);
    
    min_a[0] = min_b[0] = 1e18;
    day_a[0] = day_b[0] = 0;

    for (int i = 1; i <= n; i++) {
        if (a[i] < min_a[i - 1]) { min_a[i] = a[i]; day_a[i] = i; }
        else { min_a[i] = min_a[i - 1]; day_a[i] = day_a[i - 1]; }
        
        if (b[i] < min_b[i - 1]) { min_b[i] = b[i]; day_b[i] = i; }
        else { min_b[i] = min_b[i - 1]; day_b[i] = day_b[i - 1]; }
    }

    long long min_total_cost = 1e18;
    int best_day = -1;

    // 遍历天数 1 到 n
    for (int d = 1; d <= n; d++) {
        priority_queue<BuyItem> pq;
        long long current_total = 0;

        // 尝试把每个物品加入“背包”（优先队列）
        for (int i = 1; i <= m; i++) {
            long long actual_cost = 0;
            if (items[i].type == 1) actual_cost = items[i].cost * min_a[d];
            else actual_cost = items[i].cost * min_b[d];

            BuyItem cur = {actual_cost, items[i].id, items[i].type};

            if ((int)pq.size() < k) {
                pq.push(cur);
                current_total += actual_cost;
            } else if (!pq.empty() && pq.top().actual_cost > actual_cost) {
                // 反悔：踢掉最贵的，换入更便宜的
                current_total -= pq.top().actual_cost;
                pq.pop();
                pq.push(cur);
                current_total += actual_cost;
            }
        }

        // 如果前 d 天凑够了 k 个物品，并且花费更少，更新答案
        if ((int)pq.size() == k && current_total <= s) {
            if (current_total < min_total_cost) {
                min_total_cost = current_total;
                best_day = d;
            }
        }
    }

    if (best_day == -1) {
        cout << -1 << "\n";
        return 0;
    }

    // --- 重构输出方案 ---
    // 重新跑一次 best_day 的逻辑，拿到最终选定的物品 ID 集合
    priority_queue<BuyItem> final_pq;
    for (int i = 1; i <= m; i++) {
        long long actual_cost = 0;
        if (items[i].type == 1) actual_cost = items[i].cost * min_a[best_day];
        else actual_cost = items[i].cost * min_b[best_day];
        
        BuyItem cur = {actual_cost, items[i].id, items[i].type};
        
        if ((int)final_pq.size() < k) {
            final_pq.push(cur);
        } else if (!final_pq.empty() && final_pq.top().actual_cost > actual_cost) {
            final_pq.pop();
            final_pq.push(cur);
        }
    }

    // 将选中的物品存入集合，方便查询
    vector<bool> chosen(m + 1, false);
    while (!final_pq.empty()) {
        chosen[final_pq.top().id] = true;
        final_pq.pop();
    }

    // 输出结果
    cout << best_day << "\n";
    for (int i = 1; i <= m; i++) {
        if (chosen[i]) {
            // 根据物品类型，找到它对应的最佳购买天数
            if (items[i].type == 1) {
                cout << i << " " << day_a[best_day] << "\n";
            } else {
                cout << i << " " << day_b[best_day] << "\n";
            }
        }
    }

    return 0;
}