#include <bits/stdc++.h>
const int maxn = 1e5 + 10;
int n, m;
int ans[maxn * 4];
double mx[maxn * 4];
int query(int id, int l, int r, double k) {
    if (l == r) return mx[id] > k;
    int mid = (l + r) / 2;
    if (mx[id * 2] > k) {
        return ans[id] - ans[id * 2] + query(id * 2, l, mid, k);
    } else {
        return query(id * 2 + 1, mid + 1, r, k);
    }
    return 0;
}
void pushup(int id, int l, int r) {
    int mid = (l + r) / 2;
    ans[id] = ans[id * 2] + query(id * 2 + 1, mid + 1, r, mx[id * 2]);
    mx[id] = std::max(mx[id * 2], mx[id * 2 + 1]);
}
void add(int id, int l, int r, int x, double c) {
    if (l == r) {
        mx[id] = c;
        if (c) ans[id] = 1;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(id * 2, l, mid, x, c);
    else
        add(id * 2 + 1, mid + 1, r, x, c);
    pushup(id, l, r);
    // std::cerr << "\n"
    //           << l << " " << r << " ans=" << ans[id] << " max=" << mx[id]
    //           << "\n";
}
int main() {
    std::cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int x, y;
        std::cin >> x >> y;
        add(1, 1, n, x, (double)y / x);
        std::cout << ans[1] << "\n";
    }
    return 0;
}
