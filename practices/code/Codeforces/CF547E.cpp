// https://codeforces.com/problemset/problem/547/E
// 题意：给 n 个小写字符串和 q 次询问 (l,r,k)。
// 每次统计 s_k 在 s_l 到 s_r 中
// 各自作为子串出现的次数之和。
// 数据范围：1 <= n <= 2*10^5，1 <= q <= 5*10^5。
// 字符串总长 <= 2*10^5。
// 1 <= l <= r <= n，1 <= k <= n。
// 难度评分：2800（CF 官方）
// 算法标签：AC自动机、线段树、离线查询
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5+5;
const int MAXQ = 5e5+5;

int n,q,len;
string s[MAXN];
int endpos[MAXN];

int cntt;
int trie[MAXN][26];
int fail[MAXN];

int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cntg=1;

int dfncnt;
int dfn[MAXN];
int sz[MAXN];

int tree[MAXN<<2];
int ans[MAXQ];

struct Query{
    int k,id,w,nxt;
};
Query e[MAXQ<<1];
int h[MAXN];
int cntq=1;

int insert(string &s){
    int cur=0;
    int len=s.length();
    for(int i=0;i<len;i++){
        int path=s[i]-'a';
        if(!trie[cur][path]){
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

inline void addedge(int u,int v){
    nxt[cntg]=head[u];
    to[cntg]=v;
    head[u]=cntg++;
}

void dfs(int u){
    dfn[u]=++dfncnt;
    sz[u]=1;
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        dfs(v);
        sz[u]+=sz[v];
    }
}

void prepare(){
    setfail();

    for(int i=1;i<=cntt;i++){
        addedge(fail[i],i);
    }

    dfs(0);
    len=cntt+1;
}

// 单点增加
void add(int pos,int jobv,int l,int r,int i){
    if(l==r){
        tree[i]+=jobv;
    }
    else{
        int mid=(l+r)>>1;
        if(pos<=mid){
            add(pos,jobv,l,mid,i<<1);
        }
        else{
            add(pos,jobv,mid+1,r,i<<1|1);
        }
        tree[i]=tree[i<<1]+tree[i<<1|1];
    }
}

// 区间求和
int query(int jobl,int jobr,int l,int r,int i){
    if(jobl<=l && r<=jobr){
        return tree[i];
    }
    else{
        int mid=(l+r)>>1;
        int ans=0;
        if(jobl<=mid){
            ans+=query(jobl,jobr,l,mid,i<<1);
        }
        if(jobr>mid){
            ans+=query(jobl,jobr,mid+1,r,i<<1|1);
        }
        return ans;
    }
}

// 将询问挂在第x个字符串上
void addquery(int x,int k,int id,int w){
    e[cntq]={k,id,w,h[x]};
    h[x]=cntq++;
}

// 将第i个字符串的所有前缀贡献加入线段树
void update(int i){
    int cur=0;
    int len_s=s[i].length();
    for(int j=0;j<len_s;j++){
        int path=s[i][j]-'a';
        cur=trie[cur][path];
        add(dfn[cur],1,1,len,1);
    }
}

// 查询节点u的子树和
int query(int u){
    return query(dfn[u],dfn[u]+sz[u]-1,1,len,1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>q;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        endpos[i]=insert(s[i]);
    }

    prepare();

    for(int i=1;i<=q;i++){
        int l,r,k;
        cin>>l>>r>>k;

        // 离线前缀差分
        addquery(r,k,i,1);
        addquery(l-1,k,i,-1);
    }

    for(int i=1;i<=n;i++){
        // 加入当前字符串的贡献
        update(i);

        // 处理挂在当前位置的所有询问
        for(int j=h[i];j;j=e[j].nxt){
            int k=e[j].k;
            int id=e[j].id;
            int w=e[j].w;

            ans[id]+=w*query(endpos[k]);
        }
    }

    for(int i=1;i<=q;i++){
        cout<<ans[i]<<'\n';
    }
    return 0;
}