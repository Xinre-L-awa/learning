#include <bits/stdc++.h>
using namespace std;

bool is(int n) {
    if (n <= 1) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

vector<int> p;

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    int mi = INT_MAX;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        mi = min(mi, a[i]);
    }

    int l = 0;
    for (int i = 2; i <= mi; i++) {
        if (is(i)) {p.push_back(i); l++;}
    }

    for (int i = l - 1; i >= 0; i--) {
        int t = 0; bool f = true;
        for (int j = 0; j < n; j++) {
            if (a[j] % p[i] == 0 || (a[j] - 1) % p[i] == 0) 
                t += a[j] % p[i];
            else {
                f = false;
                break;
            }
        }
        if (!f) continue;

        if (t <= k) {
            cout << p[i];
            return 0;
        }
    }
    cout << -1;

    return 0;
}