#include<bits/stdc++.h>
int n,I,H,R;
int s[10005];
std::vector<std::pair<int,int>> vec;
int main(){
    scanf("%d%d%d%d",&n,&I,&H,&R);
    s[1]=H;
    while(R--){
        int a,b;
        scanf("%d%d",&a,&b);
        if(a>b) std::swap(a,b);
        vec.push_back({a,b});
    }
    std::sort(vec.begin(),vec.end());
    vec.erase(std::unique(vec.begin(),vec.end()),vec.end());
    for(auto _:vec){
        s[_.first+1]--;
        s[_.second]++;
    }
    int a=0;
    for(int i=1;i<=n;i++){
        a+=s[i];
        printf("%d\n",a);
    }
    return 0;
}