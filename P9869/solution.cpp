#include <bits/stdc++.h>
constexpr int maxn = 1e5 + 10, T = 1e5 + 5, F = -T, U = 0;
template <typename T>
inline T read(T& x) {
    x = 0;
    int c = getchar();
    while (!isdigit(c)) c = getchar();
    while (isdigit(c)) x = x * 10 - '0' + c, c = getchar();
    return x;
}
template <typename... T, typename type>
inline void read(type& x, T&... y) {
    read(x);
    read(y...);
}
template <typename T>
inline T abs(int x) {
    return x > 0 ? x : -x;
}
int c, t;
int n, m, ans;
int x[maxn];
bool vis[maxn], ring[maxn];
int f[maxn], siz[maxn];
inline int find(int x) { return x == f[x] ? x : f[x] = find(f[x]); }
inline void merge(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    siz[f[fx] = find(y)] += siz[fx];
}
std::stack<int> st;
void cal_ring(int xx) {
    if (vis[find(xx)]) return;
    while (!vis[xx]) {
        vis[xx] = true;
        st.push(xx);
        xx = abs(x[xx]);
    }
    int tmp = xx;
    vis[find(xx)] = true;
    int f = 1;
    while (true) {
        ring[xx] = true;
        if (x[xx] < 0) f = -f;
        xx = st.top();
        st.pop();
        if (xx == tmp) break;
    }
    while (!st.empty()) st.pop();
    if (f < 0) {
        ans += siz[find(xx)];
    }
    return;
}
inline void solve() {
    ans = 0;
    memset(vis, 0, sizeof(vis));
    memset(ring, 0, sizeof(ring));
    read(n, m);
    for (int i = 1; i <= n; i++) x[i] = i;
    while (m--) {
        char c = getchar();
        while (c != 'T' && c != 'F' && c != 'U' && c != '-' && c != '+')
            c = getchar();
        int i, j;
        if (c == 'T' || c == 'F' || c == 'U') {
            read(i);
            if (c == 'T')
                x[i] = T;
            else if (c == 'F')
                x[i] = F;
            else
                x[i] = U;
        } else {
            read(i, j);
            if (c == '+')
                x[i] = x[j];
            else
                x[i] = -x[j];
        }
    }
    for (int i = 1; i <= n; i++) f[i] = i, siz[i] = 1;
    f[T] = T;
    for (int i = 1; i <= n; i++) {
        merge(i, abs(x[i]));
    }
    int fi, fu = find(U), ft = find(T);
    for (int i = 1; i <= n; i++)
        if ((fi = find(i)) == fu)
            vis[i] = true, ans++;
        else if (fi == ft)
            vis[i] = true;

    for (int i = 1; i <= n; i++) {
        if (!vis[i]) cal_ring(i);
    }
    printf("%d\n", ans);
}
int main() {
    read(c, t);
    while (t--) solve();
    return 0;
}
