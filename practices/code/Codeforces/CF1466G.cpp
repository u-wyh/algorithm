// https://codeforces.com/problemset/problem/1466/G
// 题意：给初始串 s0 和长度 n 的小写串 t。
// 递归定义 s_i=s_(i-1)+t_i+s_(i-1)。
// 每次询问 (k,w)，求 w 在 s_k 中出现次数，
// 答案模 10^9+7。
// 数据范围：1 <= n,q <= 10^5，
// 1 <= len(s0) <= 100。
// 0 <= k <= n，len(t)=n。
// 查询串非空，总长度 <= 10^6。
// 所有字符串均由小写字母组成。
// 难度评分：2600（CF 官方）
// 算法标签：KMP、动态规划
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9+7;
const int MAXN = 1e5+5;
const int MAXM = 1e6+5;

int n,q;
string s[25];
string t;
string w;

int pw[MAXN];
int dp[MAXN][26];

int nxt[MAXM];
int cnt[26];
int m,tot;

void prepare(){
    pw[0]=1;
    for(int i=1;i<=n;i++){
        pw[i]=pw[i-1]*2%MOD;
    }
    for(int i=1;i<=n;i++){
        for(int c=0;c<26;c++){
            dp[i][c]=dp[i-1][c]*2%MOD;
        }
        dp[i][t[i]-'a']=(dp[i][t[i]-'a']+1)%MOD;
    }

    while(tot<n && s[tot].size()-1<1000000){
        s[tot+1]=s[tot]+t[tot+1]+s[tot].substr(1);
        tot++;
    }
}

void build(){
    nxt[1]=0;
    for(int i=2,j=0;i<=m;i++){
        while(j && w[i]!=w[j+1]){
            j=nxt[j];
        }
        if(w[i]==w[j+1]){
            j++;
        }
        nxt[i]=j;
    }
}

int kmp(string s){
    int ans=0;
    int len=s.length()-1;
    for(int i=1,j=0;i<=len;i++){
        while(j && s[i]!=w[j+1]){
            j=nxt[j];
        }
        if(s[i]==w[j+1]){
            j++;
        }
        if(j==m){
            ans++;
            j=nxt[j];
        }
    }
    return ans;
}

void solve(){
    int k;
    cin>>k>>w;
    m=w.length();
    w=" "+w;

    int p=0;
    while(p<=tot && s[p].length()-1<m){
        p++;
    }

    if(p>tot || p>k){
        cout<<0<<endl;
        return ;
    }

    build();

    int ans=kmp(s[p]);
    if(p==k){
        cout<<ans<<endl;
        return ;
    }

    int len=s[p].length()-1;
    string lt=s[p].substr(len-m+2,m-1);
    string rt=s[p].substr(1,m-1);

    string a=" "+lt+" "+rt;
    for(int i=0;i<26;i++){
        a[m]='a'+i;
        cnt[i]=kmp(a);
    }

    ans=ans*pw[k-p]%MOD;
    for(int i=0;i<26;i++){
        int val=(dp[k][i]-dp[p][i]*pw[k-p]%MOD+MOD)%MOD;
        ans=(ans+val*cnt[i])%MOD;
    }
    cout<<ans<<endl;
}

signed main()
{
    cin>>n>>q;
    cin>>s[0]>>t;

    s[0]=" "+s[0];
    t=" "+t;

    prepare();

    while(q--){
        solve();
    }
    return 0;
}