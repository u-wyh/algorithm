// https://codeforces.com/problemset/problem/710/F
// 题意：在线维护字符串集合 D，开始为空。
// 1 s 加入从未插入过的串，2 s 删除已有串。
// 3 s 查询 D 中所有模式在 s 中出现次数之和。
// 数据范围：1 <= m <= 3*10^5，操作串非空且小写。
// 所有操作串总长度 <= 3*10^5。
// 难度评分：2400（CF 官方）
// 算法标签：AC自动机、二进制分组
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 3e5+5;
const int MAXP = 20;
const int MAXT = MAXN*4;

int n;

string s1[MAXN];
int cnt1;
string s2[MAXN];
int cnt2;

int node[MAXT];
bool vis[MAXT];
int top;

int collect[MAXN];
int cntc;

int addroot[MAXP];
int delroot[MAXP];
int tree[MAXT][26];
int fail[MAXT];
int val[MAXT];

int nums[MAXN];
int cnt;

inline int pop(){
    return node[top--];
}

inline void push(int x){
    node[++top]=x;
    vis[x]=false;
    for(int i=0;i<26;i++){
        tree[x][i]=0;
    }
    val[x]=fail[x]=0;
}

void dfs(int u){
    if(vis[u]){
        return ;
    }
    vis[u]=true;
    collect[++cntc]=u;

    for(int i=0;i<26;i++){
        if(tree[u][i]){
            dfs(tree[u][i]);
        }
    }
}

void insert(int cur,string s,int v){
    int len=s.length()-1;
    for(int i=0;i<=len;i++){
        int path=s[i]-'a';
        if(tree[cur][path]==0){
            tree[cur][path]=pop();
        }
        cur=tree[cur][path];
    }
    val[cur]+=v;
}

void setfail(int cur){
    queue<int>q;
    for(int i=0;i<26;i++){
        if(tree[cur][i]){
            fail[tree[cur][i]]=cur;
            q.push(tree[cur][i]);
        }
        else{
            tree[cur][i]=cur;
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

int build(string *s,int v){
    // cout<<cnt<<":  ";
    // for(int i=1;i<=cnt;i++){
    //     cout<<nums[i]<<' ';
    // }
    // cout<<endl;

    int cur=pop();
    for(int i=1;i<=cnt;i++){
        insert(cur,s[nums[i]],v);
    }
    setfail(cur);
    return cur;
}

void add(string s){
    s1[++cnt1]=s;
    int now=0;
    cntc=0;
    while(addroot[now]){
        dfs(addroot[now]);
        addroot[now]=0;
        now++;
    }
    for(int i=1;i<=cntc;i++){
        push(collect[i]);
    }
    cnt=(1<<now);
    for(int i=1;i<=cnt;i++){
        nums[i]=cnt1-i+1;
    }

    addroot[now]=build(s1,1);
}

void del(string s){
    s2[++cnt2]=s;
    int now=0;
    cntc=0;
    while(delroot[now]){
        dfs(delroot[now]);
        delroot[now]=0;
        now++;
    }
    for(int i=1;i<=cntc;i++){
        push(collect[i]);
    }
    cnt=(1<<now);
    for(int i=1;i<=cnt;i++){
        nums[i]=cnt2-i+1;
    }

    delroot[now]=build(s2,1);
}

int calc(int cur,string s){
    // cout<<cur<<endl;

    int res=0;
    int len=s.length();
    for(int i=0;i<len;i++){
        int path=s[i]-'a';
        cur=tree[cur][path];
        res+=val[cur];
    }
    return res;
}

int query(string s){
    int ans=0;
    for(int i=0;i<20;i++){
        if(addroot[i]){
            ans+=calc(addroot[i],s);
        }
        if(delroot[i]){
            ans-=calc(delroot[i],s);
        }
    }
    return ans;
}

int main()
{
    for(int i=1;i<MAXT;i++){
        node[i]=i;
    }
    top=MAXT-1;

    cin>>n;
    for(int i=1;i<=n;i++){
        int op;
        string s;
        cin>>op>>s;
        if(op==1){
            add(s);
        }
        else if(op==2){
            del(s);
        }
        else{
            cout<<query(s)<<endl;
        }
    }
    return 0;
}
