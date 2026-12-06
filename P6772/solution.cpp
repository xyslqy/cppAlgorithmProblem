#include <bits/stdc++.h>
const int maxn = 300 + 10;
int n, m, t, k;
int c[maxn];
struct mat {
    int f[maxn][maxn];
    int* operator[](int x) { return f[x]; }
    void init() { memset(f, 0xcf, sizeof(f)); }
    void print() {
        for (int i = 1; i <= n * 6; i++) {
            for (int j = 1; j <= n * 6; j++) {
                if (f[i][j] < -8e8)
                    std::cerr << "-1\t";
                else
                    std::cerr << f[i][j] << "\t";
            }
            std::cerr << "\n";
        }
    }
} g[30], ans;
struct node {
    int t, x, y;
    bool operator<(node b) const { return t < b.t; }
} dy[205];
mat operator*(mat a, mat b) {
    mat c;
    c.init();
    for (int i = 1; i <= n * 6; i++) {
        for (int j = 1; j <= n * 6; j++) {
            for (int k = 1; k <= n * 6; k++) {
                c.f[i][j] = std::max(c.f[i][j], a.f[i][k] + b.f[k][j]);
            }
        }
    }
    return c;
}
void qpow(int tot) {
    for (int i = 0; tot; i++) {
        if (tot & 1) ans = ans * g[i];
        tot /= 2;
    }
}
int main() {
    std::cin >> n >> m >> t >> k;
    g[0].init();
    ans.init();
    for (int i = 1; i <= n; i++) {
        std::cin >> c[i];
        for (int j = 1; j <= 5; j++) {
            g[0][(j - 1) * n + i][j * n + i] = 0;
        }
    }
    ans[1][1] = c[1];
    ans.print();
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        g[0][w * n + u][v] = c[v];
    }
    // g[0].print();
    for (int i = 1; i < 30; i++) {
        g[i] = g[i - 1] * g[i - 1];
        // g[i].print();
    }
    for (int i = 1; i <= k; i++) {
        std::cin >> dy[i].t >> dy[i].x >> dy[i].y;
    }
    std::sort(dy + 1, dy + 1 + k);
    if (dy[k].t != t) {
        k++;
        dy[k].t = t;
        dy[k].x = 0;
        dy[k].y = 0;
    }
    int lt = 0;
    for (int i = 1; i <= k; i++) {
        int t = dy[i].t, x = dy[i].x, y = dy[i].y;
        qpow(t - lt);
        lt = t;
        for (int i = 1; i <= n * 6; i++) {
            ans[i][x] += y;
        }
        ans.print();
    }
    std::cout << ans[1][1];
    return 0;
}
