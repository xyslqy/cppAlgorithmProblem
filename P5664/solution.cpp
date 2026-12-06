#include <bits/stdc++.h>
const int maxn = 105, maxm = 2005, mod = 998244353;
int n, m;
int a[maxn][maxm];
int main() {
    std::cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            std::cin >> a[i][j];
        }
    }
    return 0;
}
