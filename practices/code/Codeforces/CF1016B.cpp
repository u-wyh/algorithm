// https://codeforces.com/problemset/problem/1016/B
// 题意：给主串 s、模式串 t 和 q 次区间询问。
// 每次给 l,r，统计 t 完整出现在 s 的
// 区间 [l,r] 中的次数，允许匹配重叠。
// 数据范围：1 <= n,m <= 1000，1 <= q <= 10^5。
// s 长 n，t 长 m，均为小写字母。
// 1 <= l <= r <= n。
// 难度评分：1300（CF 官方）
// 算法标签：KMP、前缀和
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3+5;

int n,m,k;
string s,t;
int nxt[MAXN];
int ans[MAXN];

void calcnext(){
    nxt[1]=0;
    for(int i=2,j=0;i<=m;i++){
        while(j>0 && t[i]!=t[j+1]){
            j=nxt[j];
        }
        if(t[i]==t[j+1]){
            j++;
        }
        nxt[i]=j;
    }
}

void kmp(){
    for(int i=1,j=0;i<=n;i++){
        while(j>0 && s[i]!=t[j+1]){
            j=nxt[j];
        }
        if(s[i]==t[j+1]){
            j++;
        }
        if(j==m){
            ans[i-m+1]=1;
            j=nxt[j];
        }
    }
}

int main()
{
    cin>>n>>m>>k;
    cin>>s>>t;
    s=" "+s;
    t=" "+t;

    calcnext();
    kmp();

    for(int i=1;i<=n;i++){
        // cout<<i<<":  "<<ans[i]<<endl;
        ans[i]+=ans[i-1];
    }

    for(int i=1;i<=k;i++){
        int l,r;
        cin>>l>>r;
        r=r+1-m;
        if(r<l){
            cout<<0<<endl;
        }
        else{
            cout<<(ans[r]-ans[l-1])<<endl;
        }
    }
    return 0;
}
