#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int a[N][N];     // 1 表示 '#', 0 表示 '.'
int sum[N][N];   // 二维前缀和

int f(char ch) {
    return ch == '.' ? 0 : 1;
}

int main() {
    int r, c;
    cin >> r >> c;
    for (int i = 1; i <= r; i++) {
        string s;
        cin >> s;
        for (int j = 1; j <= c; j++) {
            a[i][j] = (s[j - 1] == '#') ? 1 : 0;
            sum[i][j] = sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1] + a[i][j];
        }
    }

    for (int i = 2; i <= r; i++) {
        for (int j = 2; j <= c; j++) {
            int s = sum[i][j] - sum[i - 2][j]
                  - sum[i][j - 2] + sum[i - 2][j - 2];
            if (s == 3) {
                cout << "Bad placement.\n";
                return 0;
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            if (a[i][j] == 1 &&
               (i == 0 || a[i][j - 1] == 0) &&
               (j == 0 || a[i - 1][j] == 0)) ans++;
        }
    }

    cout << "There are " << ans << " ships.\n";

    return 0;
}