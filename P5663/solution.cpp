#include <bits/stdc++.h>
constexpr int maxn = 1e5 + 10;
int n, m, Q;
int even[maxn], odd[maxn];
std::vector<int> to[maxn];
std::queue<std::pair<int, int>> q;
inline bool bfs() {
    memset(even, 0x3f, sizeof(even));
    memset(odd, 0x3f, sizeof(odd));
    for (int y : to[1]) {
        q.push({y, 1});
        odd[y] = 1;
    }
    while (!q.empty()) {
        int x = q.front().first, v = q.front().second;
        q.pop();
        for (int y : to[x]) {
            if (v % 2 == 1) {
                if (v + 1 < even[y]) {
                    even[y] = v + 1;
                    q.push({y, v + 1});
                }
            } else {
                if (v + 1 < odd[y]) {
                    odd[y] = v + 1;
                    q.push({y, v + 1});
                }
            }
        }
    }
    return 0;
}
int main() {
    std::cin >> n >> m >> Q;
    for (int i = 1; i <= m; i++) {
        int x, y;
        std::cin >> x >> y;
        to[x].push_back(y);
        to[y].push_back(x);
    }
    bfs();
    while (Q--) {
        int s, v;
        std::cin >> s >> v;
        if (v % 2 == 0) {
            if (even[s] > v)
                puts("No");
            else
                puts("Yes");
        } else {
            if (odd[s] > v)
                puts("No");
            else
                puts("Yes");
        }
    }
    return 0;
}
