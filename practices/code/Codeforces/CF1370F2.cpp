// https://codeforces.com/problemset/problem/1370/F2
// 题意：给 n 点树，隐藏两个不同的点 s、f。
// 查询点集时返回其中到 s、f 距离和最小的点
// 及该距离和，求 s 和 f。
// 数据范围：1 <= T <= 10，2 <= n <= 1000。
// 每组最多 11 次查询，集合非空且点互异。
// 难度评分：2700（CF 官方）
// 算法标签：交互题、二分查找、深度优先搜索
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3+5;

int n;

int head[MAXN];
int nxt[MAXN<<1];
int to[MAXN<<1];
int cntg=1;

int dep[MAXN];

inline void addedge(int u,int v){
    nxt[cntg]=head[u];
    to[cntg]=v;
    head[u]=cntg++;
}

int x,d;

void ask(int depth){
    int cnt=0;
    for(int i=1;i<=n;i++){
        if(dep[i]==depth){
            cnt++;
        }
    }
    if(cnt==0){
        d=-1;
        return ;
    }
    cout<<"? "<<cnt<<' ';
    for(int i=1;i<=n;i++){
        if(dep[i]==depth){
            cout<<i<<' ';
        }
    }
    cout<<endl;
    cin>>x>>d;
}

void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v!=fa){
            dfs(v,u);
        }
    }
}

void solve(){
    dep[0]=-1;
    cin>>n;
    for(int i=1;i<=n;i++){
        head[i]=0;
        dep[i]=0;
    }
    cntg=1;

    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        addedge(u,v);
        addedge(v,u);
    }

    ask(0);
    int dis=d;
    dfs(x,0);

    int l=(d+1)/2,r=d,s=x;
    int now=0;
    while(l<=r){
        int mid=(l+r)>>1;
        ask(mid);
        if(d==-1){
            r=mid-1;
        }
        if(d==dis){
            s=x;
            l=mid+1;
        }
        else{
            r=mid-1;
        }
    }
    
    dfs(s,0);
    ask(dis);
    cout<<"! "<<s<<' '<<x<<endl;
    string res;
    cin>>res;
}

int main()
{
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
