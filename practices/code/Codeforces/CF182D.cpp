// https://codeforces.com/problemset/problem/182/D
// 题意：给两个非空小写字符串 s,t。
// 若一个串重复若干次能得到原串，称其为约串。
// 求两个字符串共有多少个不同的约串。
// 数据范围：1 <= len(s),len(t) <= 10^5。
// 难度评分：1400（CF 官方）
// 算法标签：KMP、最大公约数、枚举
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5;

int n,m;
string s;
string t;
int nxt[MAXN];

int gcd(int a,int b){
    return b==0?a:gcd(b,a%b);
}

bool check(int len){
    for(int i=1;i<=len;i++){
        if(s[i]!=t[i]){
            return false;
        }
    }
    for(int i=1;i<=n;i++){
        int to=i%len;
        if(to==0){
            to=len;
        }

        if(s[i]!=s[to]){
            return false;
        }
    }
    for(int i=1;i<=m;i++){
        int to=i%len;
        if(to==0){
            to=len;
        }

        if(t[i]!=t[to]){
            return false;
        }
    }
    return true;
}

void calcnext(int n){
    nxt[1]=0;
    for(int i=2,j=0;i<=n;i++){
        while(j>0 && s[i]!=s[j+1]){
            j=nxt[j];
        }
        if(s[i]==s[j+1]){
            j++;
        }
        nxt[i]=j;
    }
}

int main()
{
    cin>>s>>t;
    n=s.length();
    m=t.length();

    s=" "+s;
    t=" "+t;

    int len=gcd(n,m);
    if(check(len)){
        calcnext(len);
        int d=nxt[len];
        d=len-d;
        if(len%d!=0){
            cout<<1<<endl;
            return 0;
        }
        d=len/d;
        int ans=0;
        for(int i=1;i<=d;i++){
            if(d%i==0){
                ans++;
            }
        }
        cout<<ans<<endl;
    }
    else{
        cout<<0<<endl;
    }
    return 0;
}
