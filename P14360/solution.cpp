#include <bits/stdc++.h>
const int maxn = 5005, mod = 998244353;
int f[maxn];
int n, a[maxn];
int ans = 0, s[maxn];
int pow2[maxn];
int main() {
    std::cin >> n;
    for (int i = 1; i <= n; i++) std::cin >> a[i], s[i] = s[i - 1] + a[i];
    std::sort(a + 1, a + 1 + n);
    f[0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = a[i]; j >= 0; j--) {
            ans = (ans + f[j]) % mod;
        }
        for (int j = 5000 - a[i]; j >= 0; j--) {
            f[j + a[i]] = (f[j + a[i]] + f[j]) % mod;
        }
    }
    pow2[0] = 1;
    for (int i = 1; i <= n; i++) {
        pow2[i] = (pow2[i - 1] * 2) % mod;
    }
    std::cout << (pow2[n] + mod - ans - 1) % mod;
    return 0;
}
