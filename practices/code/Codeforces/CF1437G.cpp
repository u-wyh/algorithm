// https://codeforces.com/problemset/problem/1437/G
// 题意：给 n 个名字字符串，初始权值均为 0。
// 操作 1 i x 将第 i 个名字权值改为 x。
// 操作 2 q 查询作为 q 子串的名字的最大权值。
// 若没有匹配名字，输出 -1。
// 数据范围：1 <= n, m <= 3*10^5，1 <= i <= n。
// 0 <= x <= 10^9。
// 名字和查询串均为小写字母。
// 二者各自的总长度均 <= 3*10^5。
// 难度评分：2600（CF 官方）
// 算法标签：AC自动机、树链剖分、线段树
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 3e5+5;
const int MAXM = 3e5+5;

int n,m,len;

string s[MAXN];
int endpos[MAXN];

int cntt;
int trie[MAXM][26];
int fail[MAXM];
int val[MAXM];

multiset<int> st[MAXM];
int w[MAXN];

int head[MAXM];
int nxt[MAXM];
int to[MAXM];
int cntg=1;

int dfncnt;
int dfn[MAXM];
int seg[MAXM];
int top[MAXM];
int son[MAXM];
int fa[MAXM];
int sz[MAXM];
int dep[MAXM];

int tree[MAXM<<2];

int tim[MAXM];

int insert(string s){
    int len=s.length();
    int cur=0;
    val[0]=-1;
    for(int i=0;i<len;i++){
        int path=s[i]-'a';
        if(trie[cur][path]==0){
            trie[cur][path]=++cntt;
            val[cntt]=-1;
        }
        cur=trie[cur][path];
    }
    val[cur]=0;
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

void dfs1(int u,int f){
    dep[u]=dep[f]+1;
    fa[u]=f;
    sz[u]=1;
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v!=f){
            dfs1(v,u);
            if(!son[u] || sz[v]>sz[son[u]]){
                son[u]=v;
            }
            sz[u]+=sz[v];
        }
    }
}

void dfs2(int u,int t){
    dfn[u]=++dfncnt;
    seg[dfncnt]=u;
    top[u]=t;
    if(son[u]){
        dfs2(son[u],t);
    }
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v!=fa[u] && v!=son[u]){
            dfs2(v,v);
        }
    }
}

int query(int jobl,int jobr,int l,int r,int i){
    if(jobl<=l && r<=jobr){
        return tree[i];
    }
    else{
        int ans=-1;
        int mid=(l+r)>>1;
        if(jobl<=mid){
            ans=max(ans,query(jobl,jobr,l,mid,i<<1));
        }
        if(jobr>mid){
            ans=max(ans,query(jobl,jobr,mid+1,r,i<<1|1));
        }
        return ans;
    }
}

void update(int pos,int jobv,int l,int r,int i){
    if(l==r){
        tree[i]=jobv;
    }
    else{
        int mid=(l+r)>>1;
        if(pos<=mid){
            update(pos,jobv,l,mid,i<<1);
        }
        else{
            update(pos,jobv,mid+1,r,i<<1|1);
        }

        tree[i]=max(tree[i<<1],tree[i<<1|1]);
    }
}

void build(int l,int r,int i){
    if(l==r){
        tree[i]=val[seg[l]];
    }
    else{
        int mid=(l+r)>>1;
        build(l,mid,i<<1);
        build(mid+1,r,i<<1|1);
        tree[i]=max(tree[i<<1],tree[i<<1|1]);
    }
}

void prepare(){
    setfail();

    for(int i=1;i<=cntt;i++){
        addedge(fail[i],i);
    }
    dfs1(0,0);
    dfs2(0,0);

    len=cntt+1;

    build(1,len,1);
}

void update(int i,int v){
    int u=endpos[i];

    // 删除原来的权值
    st[u].erase(st[u].find(w[i]));

    // 插入新的权值
    w[i]=v;
    st[u].insert(v);

    // 维护该节点的最大权值
    update(dfn[u],*st[u].rbegin(),1,len,1);
}

int query(int x,int t){
    if(tim[x]==t){
        return -1;
    }
    tim[x]=t;
    int ans=-1;
    while(top[x]!=0){
        ans=max(ans,query(dfn[top[x]],dfn[x],1,len,1));
        x=fa[top[x]];
    }
    ans=max(ans,query(1,dfn[x],1,len,1));
    return ans;
}

int main()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        endpos[i]=insert(s[i]);
        st[endpos[i]].insert(0);
    }

    prepare();

    for(int i=1;i<=m;i++){
        int op;
        cin>>op;
        if(op==1){
            int pos,jobv;
            cin>>pos>>jobv;
            update(pos,jobv);
        }
        else{
            string s;
            cin>>s;
            int cur=0;
            int ans=-1;
            for(int j=0;j<s.length();j++){
                int path=s[j]-'a';
                cur=trie[cur][path];
                ans=max(ans,query(cur,i));
            }
            cout<<ans<<endl;
        }
    }
    return 0;
}
