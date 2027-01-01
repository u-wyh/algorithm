// https://codeforces.com/problemset/problem/696/D
// 题意：给 n 个带正权的模式串和长度上限 l。
// 构造一个不超过 l 个小写字母的字符串，
// 每次匹配增加对应权值，求最大总权值。
// 数据范围：1 <= n <= 200，1 <= l <= 10^14。
// 1 <= a_i <= 100，模式串总长 <= 200。
// 难度评分：2500（CF 官方）
// 算法标签：AC自动机、矩阵快速幂
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 205;
const int INF = 1ll<<62;

int n,l;
int a[MAXN];

int cnt;
int trie[MAXN][26];
int fail[MAXN];
int val[MAXN];

void insert(string s,int w){
    int u=0;
    int len=s.length();
    for(int i=0;i<len;i++){
        int x=s[i]-'a';
        if(!trie[u][x]){
            trie[u][x]=++cnt;
        }
        u=trie[u][x];
    }
    val[u]+=w;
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

        // 累加所有匹配成功的模式串的贡献
        val[u]+=val[fail[u]];

        for(int i=0;i<26;i++){
            int v=trie[u][i];
            if(v){
                fail[v]=trie[fail[u]][i];
                q.push(v);
            }
            else{
                trie[u][i]=trie[fail[u]][i];
            }
        }
    }
}

vector<vector<int>> mul(vector<vector<int>> a,vector<vector<int>> b){
    int n=a.size();
    int q=a[0].size();
    int m=b[0].size();
    vector<vector<int>>res(n,vector<int>(m,-INF));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            for(int k=0;k<q;k++){
                if(a[i][k]==INF || b[k][j]==-INF){
                    continue;
                }
                res[i][j]=max(res[i][j],a[i][k]+b[k][j]);
            }
        }
    }  
    return res;
}

vector<vector<int>> power(vector<vector<int>> a,int b){
    int n=a.size();
    vector<vector<int>>res(n,vector(n,-INF));
    for(int i=0;i<n;i++){
        res[i][i]=0;
    }
    while(b){
        if(b&1){
            res=mul(res,a);
        }
        b>>=1;
        a=mul(a,a);
    }
    return res;
}

signed main()
{
    cin>>n>>l;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    for(int i=1;i<=n;i++){
        string s;
        cin>>s;
        insert(s,a[i]);
    }
    setfail();

    vector<vector<int>> base(cnt+1,vector(cnt+1,-INF));
    for(int i=0;i<=cnt;i++){
        for(int j=0;j<26;j++){
            int v=trie[i][j];
            base[i][v]=val[v];
        }
    }

    vector<vector<int>> ans=power(base,l);

    int res=0;
    for(int i=0;i<=cnt;i++){
        res=max(res,ans[0][i]);
    }
    cout<<res<<endl;
    return 0;
}
