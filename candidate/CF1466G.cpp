// https://codeforces.com/problemset/problem/1466/G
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