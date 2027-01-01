// https://codeforces.com/problemset/problem/86/C
// 题意：给长度 n 和 m 个短 DNA 模式串。
// 求长度 n 的 DNA 串中，每个位置都被
// 至少一次模式匹配覆盖的不同串数。
// 输出答案模 10^9+9。
// 数据范围：1 <= n <= 1000，1 <= m <= 10。
// 1 <= len(s_i) <= 10，字符为 A/C/G/T。
// 允许重复模式串。
// 难度评分：2500（CF 官方）
// 算法标签：AC自动机、动态规划
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e3+5;
const int MAXM = 105;
const int MOD = 1e9+9;
const int INF = 1e18;

int n,m;
string s[11];
int len[11];
int dp[MAXN][MAXM][12];

int trie[MAXM][4];
int fail[MAXM];
int val[MAXM];
int cntt;

int change(char c){
    if(c=='A'){
        return 0;
    }
    else if(c=='T'){
        return 1;
    }
    else if(c=='C'){
        return 2;
    }
    else{
        return 3;
    }
}

void insert(string s,int x){
    int len=s.length();
    int cur=0;
    for(int i=0;i<len;i++){
        int path=change(s[i]);
        if(trie[cur][path]==0){
            trie[cur][path]=++cntt;
        }
        cur=trie[cur][path];
    }
    val[cur]=x;
}

void setfail(){
    queue<int>q;
    for(int i=0;i<4;i++){
        if(trie[0][i]){
            q.push(trie[0][i]);
        }
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        val[u]=max(val[u],val[fail[u]]);
        for(int i=0;i<4;i++){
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

signed main()
{
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        cin>>s[i];
        len[i]=s[i].length();
        insert(s[i],len[i]);
    }
    setfail();

    dp[0][0][0]=1;

    for(int i=0;i<n;i++){
        for(int j=0;j<=cntt;j++){
            for(int k=0;k<10;k++){
                if(dp[i][j][k]==0){
                    continue;
                }

                for(int x=0;x<4;x++){
                    int v=trie[j][x];
                    int nk=k+1;
                    if(val[v]>=nk){
                        dp[i+1][v][0]+=dp[i][j][k];
                        dp[i+1][v][0]%=MOD;
                    }
                    else{
                        if(nk<10){
                            dp[i+1][v][nk]+=dp[i][j][k];
                            dp[i+1][v][nk]%=MOD;
                        }
                    }
                }
            }
        }
    }

    int ans=0;
    for(int i=0;i<=cntt;i++){
        ans=(ans+dp[n][i][0])%MOD;
    }
    cout<<ans<<endl;
    return 0;
}
