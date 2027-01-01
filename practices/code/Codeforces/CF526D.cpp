// https://codeforces.com/problemset/problem/526/D
// 题意：给长度 n 的串 s 和整数 k。
// 若一个前缀能写成 (AB)^k+A 的形式，
// 其中 A、B 可为空，则是合法前缀。
// 依次输出每个非空前缀是否合法的 01 串。
// 数据范围：1 <= n,k <= 10^6，s 为小写字母串。
// 难度评分：2200（CF 官方）
// 算法标签：KMP
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6+5;

int n,k;
string s;
int nxt[MAXN];

void calcnext(){
    nxt[1]=0;
    for(int i=2,j=0;i<=n;i++){
        while(j && s[i]!=s[j+1]){
            j=nxt[j];
        }

        if(s[i]==s[j+1]){
            j++;
        }

        nxt[i]=j;
    }
}

void solve(){
    s=" "+s;
    calcnext();
    for(int i=1;i<=n;i++){
        // cout<<i<<":  "<<nxt[i]<<endl;
        int p=i-nxt[i];
        int x=i/k/p*p;
        if(x*(k+1)>=i){
            cout<<1;
        }
        else{
            cout<<0;
        }
    }
}

int main()
{
    cin>>n>>k>>s;
    if(k==1){
        for(int i=1;i<=n;i++){
            cout<<1;
        }
    }
    else{
        solve();
    }
    return 0;
}
