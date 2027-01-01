// https://codeforces.com/problemset/problem/1163/D
// 题意：给含星号的字符串 c 和模式串 s、t。
// 每个星号可替换为任意小写字母。
// 求替换后 s 的出现次数减 t 的出现次数的最大值。
// 数据范围：1 <= len(c) <= 1000（含星号）。
// 1 <= len(s), len(t) <= 50，s != t，均为小写字母。
// 难度评分：2100（CF 官方）
// 算法标签：AC自动机、动态规划
#include<bits/stdc++.h>
using namespace std;
const int INF = 1e9;
const int MAXN = 1e3+5;
const int MAXM = 105;

string s1,s2,s3;

int nodecnt;
int trie[MAXM][26];
int fail[MAXM];
int val[MAXM];

int dp[MAXN][MAXM];

void insert(string s,int v){
    int u=0;
    int len=s.length()-1;
    for(int i=1;i<=len;i++){
        int path=s[i]-'a';
        if(trie[u][path]==0){
            trie[u][path]=++nodecnt;
        }
        u=trie[u][path];
    }
    val[u]+=v;
}

void setfail(){
    queue<int>q;
    for(int i=0;i<26;i++){
        if(trie[0][i]){
            q.push(trie[0][i]);
        }
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        val[u]+=val[fail[u]];
        for(int i=0;i<26;i++){
            if(trie[u][i]==0){
                trie[u][i]=trie[fail[u]][i];
            }
            else{
                fail[trie[u][i]]=trie[fail[u]][i];
                q.push(trie[u][i]);
            }
        }
    }
}

int main()
{
    cin>>s1>>s2>>s3;
    int n=s1.length();
    s1=" "+s1;
    s2=" "+s2;
    s3=" "+s3;

    insert(s2,1);
    insert(s3,-1);
    setfail();

    for(int i=0;i<=n;i++){
        for(int j=0;j<=nodecnt;j++){
            dp[i][j]=-INF;
        }
    }
    dp[0][0]=0;

    for(int i=1;i<=n;i++){
        int l=0,r=25;
        if(s1[i]!='*'){
            l=r=s1[i]-'a';
        }
        for(int j=0;j<=nodecnt;j++){
            if(dp[i-1][j]==-INF){
                continue;
            }
            for(int k=l;k<=r;k++){
                int v=trie[j][k];
                dp[i][v]=max(dp[i][v],dp[i-1][j]+val[v]);
            }
        }
    }

    int ans=-INF;
    for(int i=0;i<=nodecnt;i++){
        ans=max(ans,dp[n][i]);
    }
    cout<<ans<<endl;
    return 0;
}
