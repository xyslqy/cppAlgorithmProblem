#include <bits/stdc++.h>

#include <algorithm>
const int maxn = 1e5 + 10;
int t;
int n;
int pos[maxn], cntx[maxn], cnty[maxn];
char d[maxn];
int solve() {
    std::vector<int> a;
    memset(cntx, 0, sizeof(cntx));
    memset(cnty, 0, sizeof(cnty));
    std::cin >> n;
    for (int i = 1; i <= n; i++) {
        int x, y;
        std::cin >> x >> y >> d[i];
        if (d[i] == 'U' || d[i] == 'D') {
            pos[i] = y;
        } else {
            pos[i] = x;
        }
        a.push_back(pos[i]);
    }
    std::sort(a.begin(), a.end());
    a.erase(std::unique(a.begin(), a.end()), a.end());
    int vx = 0, vy = 0;
    for (int i = 1; i <= n; i++) {
        pos[i] = std::lower_bound(a.begin(), a.end(), pos[i]) - a.begin();
        if (d[i] == 'U') {
            cnty[pos[i]]++;
        }
        if (d[i] == 'D') {
            cnty[pos[i] + 1]--;
            vy++;
        }
        if (d[i] == 'L') {
            cntx[pos[i] + 1]--;
            vx++;
        }
        if (d[i] == 'R') {
            cntx[pos[i]]++;
        }
    }
    int maxx = 0, maxy = 0;
    for (int i = 0; i < a.size(); i++) {
        vx += cntx[i];
        vy += cnty[i];
        maxx = std::max(maxx, vx);
        maxy = std::max(maxy, vy);
    }
    return maxx + maxy;
}

int main() {
    std::cin >> t;
    while (t--) {
        std::cout << solve() << "\n";
    }
    return 0;
}
