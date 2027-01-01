// https://codeforces.com/problemset/problem/1202/E
// 题意：给主串 t 和 n 个小写模式串。
// 求所有有序对 (i,j) 的拼接串
// s_i+s_j 在 t 中出现次数的总和。
// 数据范围：1 <= n, len(t) <= 2*10^5。
// 模式串非空，总长度 <= 2*10^5。
// 难度评分：2400（CF 官方）
// 算法标签：AC自动机
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5+5;

string t;
int st[MAXN];
int en[MAXN];

int tree[MAXN][26];
int val[MAXN];
int fail[MAXN];
int nodecnt;

int n;
string s[MAXN];

void insert(string s){
    int cur=0;
    for(int i=0;i<s.length();i++){
        int path=s[i]-'a';
        if(tree[cur][path]==0){
            tree[cur][path]=++nodecnt;
        }
        cur=tree[cur][path];
    }
    val[cur]+=1;
}

void setfail(){
    queue<int>q;
    for(int i=0;i<26;i++){
        if(tree[0][i]){
            q.push(tree[0][i]);
        }
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        val[u]+=val[fail[u]];
        for(int i=0;i<26;i++){
            if(tree[u][i]==0){
                tree[u][i]=tree[fail[u]][i];
            }
            else{
                fail[tree[u][i]]=tree[fail[u]][i];
                q.push(tree[u][i]);
            }
        }
    }
}

int main()
{
    cin>>t;
    t=" "+t;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];
    }

    for(int i=1;i<=n;i++){
        insert(s[i]);
    }
    setfail();

    int len=t.length()-1;
    int cur=0;
    for(int i=1;i<=len;i++){
        cur=tree[cur][t[i]-'a'];
        st[i]=val[cur];
    }
    // cout<<888<<endl;

    for(int i=0;i<=nodecnt;i++){
        fail[i]=0;
        val[i]=0;
        for(int j=0;j<26;j++){
            tree[i][j]=0;
        }
    }
    nodecnt=0;

    for(int i=1;i<=n;i++){
        int len=s[i].length();
        for(int l=0,r=len-1;l<r;l++,r--){
            swap(s[i][l],s[i][r]);
        }
        insert(s[i]);
    }
    setfail();

    // cout<<999<<endl;
    cur=0;
    for(int i=len;i>=1;i--){
        cur=tree[cur][t[i]-'a'];
        en[i]=val[cur];
    }

    long long ans=0;
    for(int i=1;i<len;i++){
        ans+=1ll*st[i]*en[i+1];
    }
    cout<<ans<<endl;
    return 0;
}
