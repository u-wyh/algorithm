// https://codeforces.com/problemset/problem/1400/F
// 题意：给数字串 s 和整数 x。
// 若子串数字和为 x，且其中没有数字和为
// x 的真因数的子串，则称其为 x-prime。
// 求最少删除几位，使剩余串没有这类子串。
// 数据范围：1 <= len(s) <= 1000，数字为 1 到 9。
// 1 <= x <= 20。
// 难度评分：2800（CF 官方）
// 算法标签：AC自动机、动态规划、深度优先搜索
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e3+5;
const int MAXM = 1e3+5;

string s;
int x;

int cnt=0;
int nums[21];

int trie[MAXN][10];
bool endpos[MAXN];
int fail[MAXN];
int cntt;

int dp[MAXM][MAXN];

void insert(){
    int cur=0;
    for(int i=1;i<=cnt;i++){
        int path=nums[i];
        if(trie[cur][path]==0){
            trie[cur][path]=++cntt;
        }
        cur=trie[cur][path];
    }
    endpos[cur]=true;
}

bool check(){
    int now=0;
    for(int i=cnt;i>0;i--){
        now+=nums[i];
        if(x%now==0 && now!=x){
            return false;
        }
    }
    return true;
}

void dfs(int rest){
    if(rest==0){
        // cout<<cnt<<":   ";
        // for(int i=1;i<=cnt;i++){
        //     cout<<nums[i]<<' ';
        // }
        // cout<<endl;
        insert();
    }
    for(int i=1;i<=min(9,rest);i++){
        nums[++cnt]=i;
        if(check()){
            dfs(rest-i);
        }
        --cnt;
    }
}

void setfail(){
    queue<int>q;
    for(int i=1;i<=9;i++){
        if(trie[0][i]){
            q.push(trie[0][i]);
        }
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        endpos[u]|=endpos[fail[u]];
        for(int i=1;i<=9;i++){
            if(trie[u][i]){
                fail[trie[u][i]]=trie[fail[u]][i];
                q.push(trie[u][i]);
            }
            else{
                trie[u][i]=trie[fail[u]][i];
            }
        }
    }
}

int main()
{
    cin>>s>>x;
    dfs(x);
    setfail();

    // for(int i=1;i<=20;i++){
    //     x=i;
    //     cntt=0;
    //     dfs(i);
    //     cout<<i<<":   "<<cntt<<endl;
    //     for(int j=0;j<=cntt;j++){
    //         for(int k=1;k<=9;k++){
    //             trie[j][k]=0;
    //         }
    //     }
    // }

    int n=s.length();
    for(int i=0;i<=n;i++){
        for(int j=0;j<=cntt;j++){
            dp[i][j]=n;
        }
    }
    dp[0][0]=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<=cntt;j++){
            dp[i+1][j]=min(dp[i][j]+1,dp[i+1][j]);
            int v=trie[j][s[i]-'0'];
            if(!endpos[v]){
                dp[i+1][v]=min(dp[i+1][v],dp[i][j]);
            }
        }
    }

    int ans=n;
    for(int i=0;i<=cntt;i++){
        ans=min(ans,dp[n][i]);
    }
    cout<<ans<<endl;
    return 0;
}
