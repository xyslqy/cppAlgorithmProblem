#include <bits/stdc++.h>
#include <cstdio>
using ull = unsigned long long;
const int maxn = 4e7 + 10;
template <typename T>
inline T read(T& x) {
    x = 0;
    int c = getchar();
    while (!isdigit(c)) c = getchar();
    while (isdigit(c)) x = x * 10 - '0' + c, c = getchar();
    return x;
}
int n;
ull a[maxn];
int nxt[maxn], pre[maxn], l[maxn], r[maxn];
ull sum[maxn];
int tot, st, ed;
inline void ins(int pos) {
    nxt[pre[ed]] = ++tot;
    pre[ed] = tot;
    sum[tot] = a[pos];
    r[tot] = l[tot] = pos;
}
inline void del(int pos){
    nxt[pre[pos]]=nxt[pos];
    pre[nxt[pos]]=pre[pos];
}
inline void delf(int pos){
    sum[pre[pos]]+=sum[pos];
    r[pre[pos]]=l[pos]++;
    if(l[pos]>r[pos]) del(pos);
}
int main() {
    int type;
    read(n);
    read(type);
    if (type == 1)
        return 0;
    else {
        for (int i = 1; i <= n; i++) read(a[i]);
    }
    st = ++tot;
    ed = ++tot;
    nxt[st] = ed;
    pre[ed] = st;
    for (int i = 1; i <= n; i++) {
        if (sum[pre[ed]] >= sum[pre[pre[ed]]]) {
            ins(i);
        } else {
            r[pre[ed]] = i;
            sum[pre[ed]] += a[i];
        }
    }
    if(sum[pre[ed]]<sum[pre[pre[ed]]]){
        r[pre[pre[ed]]]=n;
        sum[pre[pre[ed]]]+=sum[pre[ed]];
        del(pre[ed]);
    }
    ull ans=0;
    for(int p=nxt[st];p!=ed;p=nxt[p]){
        while(sum[p]+a[l[nxt[p]]]<=sum[nxt[p]]-a[l[nxt[p]]]){
            delf(nxt[p]);
        }
        std::cerr<<l[p]<<" "<<r[p]<<"\n";
        getchar();
        ans+=sum[p]*sum[p];
    }
    std::cout<<ans;
    return 0;
}
