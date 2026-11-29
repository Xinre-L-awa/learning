#include <bits/stdc++.h>
using namespace std;

int f[202][7];

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    memset(f, 0, sizeof(f));

    f[1][1] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j <= k; j++) {
            if (i < j) f[i][j] = 0;
            else f[i][j] = f[i - 1][j - 1] + f[i - j][j];
        }
    }

    cout << f[n][k];

    return 0;
}