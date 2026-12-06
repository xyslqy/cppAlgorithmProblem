#include <bits/stdc++.h>
const int maxn = 105;
int n, m;
int w[maxn], v[maxn], d[maxn], dfn[maxn], low[maxn], idx, cnt;
int W[maxn], V[maxn];
int col[maxn];
bool ins[maxn], r[maxn];
std::stack<int> st;
std::vector<int> to[maxn];
void tarjan(int x) {
    dfn[x] = low[x] = ++idx;
    ins[x] = true;
    st.push(x);
    if (d[x] != 0) {
        int y = d[x];
        if (!dfn[y]) {
            tarjan(y);
            low[x] = std::min(low[x], low[y]);
        } else if (ins[y])
            low[x] = std::min(low[x], dfn[y]);
    }
    if (low[x] == dfn[x]) {
        cnt++;
        for (;;) {
            int u = st.top();
            st.pop();
            ins[u] = false;
            col[u] = cnt;
            W[cnt] += w[u];
            V[cnt] += v[u];
            if (u == x) break;
        }
    }
}
int f[maxn][505];
void dfs(int x) {
    for (int i = m; i >= W[x]; i--) {
        f[x][i] = V[x];
    }
    for (int y : to[x]) {
        dfs(y);
        for (int i = m - W[x]; i >= 0; i--) {
            for (int j = 0; j <= i; j++) {
                f[x][i + W[x]] =
                    std::max(f[x][i + W[x]], f[x][i + W[x] - j] + f[y][j]);
            }
        }
    }
}
int main() {
    std::cin >> n >> m;
    for (int i = 1; i <= n; i++) std::cin >> w[i];
    for (int i = 1; i <= n; i++) std::cin >> v[i];
    for (int i = 1; i <= n; i++) std::cin >> d[i];
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int y = 1; y <= n; y++) {
        int x = d[y];
        if (x == 0) continue;
        if (col[x] != col[y]) {
            to[col[x]].push_back(col[y]);
            r[col[y]] = 1;
        }
    }
    for (int i = 1; i <= cnt; i++) {
        if (r[i] == 0) {
            to[0].push_back(i);
        }
    }
    dfs(0);
    std::cout << f[0][m];
    return 0;
}
