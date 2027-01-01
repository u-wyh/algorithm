// https://codeforces.com/problemset/problem/163/E
// 题意：给 k 个姓氏字符串，初始全部启用。
// +i 启用、-i 禁用第 i 个姓氏，重复操作无效。
// ?s 查询所有启用姓氏在 s 中出现次数之和。
// 数据范围：1 <= n, k <= 10^5，n 为操作次数。
// 姓氏和查询串都非空，仅含小写字母。
// 两类字符串总长各 <= 10^6。
// 难度评分：2800（CF 官方）
// 算法标签：AC自动机、树链剖分、线段树
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5;
const int MAXM = 1e6+5;

int n,m;

string s[MAXN];
int endpos[MAXN];
bool vis[MAXN];

int cntt;
int trie[MAXM][26];
int fail[MAXM];

int head[MAXM];
int nxt[MAXM];
int to[MAXM];
int cntg=1;

int dfncnt;
int dfn[MAXM];
int seg[MAXM];
int top[MAXM];
int fa[MAXM];
int son[MAXM];
int sz[MAXM];
int dep[MAXM];

int len;
int tree[MAXM<<2];
int tag[MAXM<<2]; 

int insert(string s){
    int cur=0;
    int len=s.length();
    for(int i=0;i<len;i++){
        int path=s[i]-'a';
        if(trie[cur][path]==0){
            trie[cur][path]=++cntt;
        }
        cur=trie[cur][path];
    }
    return cur;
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

inline void addedge(int u,int v){
    nxt[cntg]=head[u];
    to[cntg]=v;
    head[u]=cntg++;
}

void dfs1(int u,int f){
    fa[u]=f;
    dep[u]=dep[f]+1;
    sz[u]=1;
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        dfs1(v,u);
        sz[u]+=sz[v];
        if(son[u]==0 || sz[son[u]]<sz[v]){
            son[u]=v;
        }
    }
}

void dfs2(int u,int t){
    top[u]=t;
    dfn[u]=++dfncnt;
    seg[dfncnt]=u;
    if(son[u]){
        dfs2(son[u],t);
    }
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v!=son[u]){
            dfs2(v,v);
        }
    }
}

void lazy(int i,int v){
    tag[i]+=v;
    tree[i]+=v;
}

void down(int i){
    if(tag[i]){
        lazy(i<<1,tag[i]);
        lazy(i<<1|1,tag[i]);
        tag[i]=0;
    }
}

void add(int jobl,int jobr,int jobv,int l,int r,int i){
    if(jobl<=l && r<=jobr){
        lazy(i,jobv);
    }
    else{
        int mid=(l+r)>>1;
        down(i);
        if(jobl<=mid){
            add(jobl,jobr,jobv,l,mid,i<<1);
        }
        if(jobr>mid){
            add(jobl,jobr,jobv,mid+1,r,i<<1|1);
        }
    }
}

int query(int pos,int l,int r,int i){
    if(l==r){
        return tree[i];
    }
    else{
        down(i);
        int mid=(l+r)>>1;
        if(pos<=mid){
            return query(pos,l,mid,i<<1);
        }
        else{
            return query(pos,mid+1,r,i<<1|1);
        }
    }
}

void prepare(){
    setfail();

    for(int i=1;i<=cntt;i++){
        addedge(fail[i],i);
    }

    dfs1(0,0);
    dfs2(0,0);

    len=1+cntt;
    for(int i=1;i<=n;i++){
        int d=endpos[i];
        add(dfn[d],dfn[d]+sz[d]-1,1,1,len,1);
    }
}

void add(int x,int v){
    add(dfn[x],dfn[x]+sz[x]-1,v,1,len,1);
}

int main()
{
    cin>>m>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        vis[i]=true;
        endpos[i]=insert(s[i]);
    }

    prepare();

    for(int i=1;i<=m;i++){
        char op;
        cin>>op;
        if(op=='?'){
            string s;
            cin>>s;
            int ans=0;
            int cur=0;
            for(int j=0;j<s.length();j++){
                int path=s[j]-'a';
                cur=trie[cur][path];
                ans+=query(dfn[cur],1,len,1);
            }
            cout<<ans<<endl;
        }
        else if(op=='+'){
            int v;
            cin>>v;
            if(!vis[v]){
                vis[v]=true;
                add(endpos[v],1);
            }
        }
        else{
            int v;
            cin>>v;
            if(vis[v]){
                vis[v]=false;
                add(endpos[v],-1);
            }
        }
    }
    return 0;
}
