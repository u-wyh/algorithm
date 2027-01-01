// https://codeforces.com/problemset/problem/1773/I
// 题意：隐藏整数 n，可查询 n! 的任意十进制位。
// 从最低位开始编号为 0，超出位数时返回 0。
// 在限制内确定 n。
// 数据范围：1 <= T <= 100，1 <= n <= 5982。
// n! 不超过 20000 位。
// 每组最多 10 次查询，0 <= k < 20000。
// 难度评分：2500（CF 官方）
// 算法标签：交互题、高精度、贪心
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 6e3;
const int MAXM = 20005;

int len[MAXN];
int val[MAXN][MAXM];

struct node{
    int cnt;
    int id[MAXN];
    int pos;
    int son[10];
};
node tree[MAXN<<1];
int nodecnt;

int numcnt[10];

inline void build(int u,int dep){
    // if(dep>=12){
    //     cout<<dep<<endl;
    // }
    if(tree[u].cnt==1){
        return ;
    }

    int best=tree[u].cnt;

    int maxlen=0;
    for(int i=1;i<=tree[u].cnt;i++){
        int id=tree[u].id[i];
        maxlen=max(maxlen,len[id]);
    }
    for(int i=0;i<maxlen;i++){
        for(int v=0;v<10;v++){
            numcnt[v]=0;
        }
        int maxval=0;
        for(int j=1;j<=tree[u].cnt;j++){
            int id=tree[u].id[j];
            numcnt[val[id][i]]++;
            maxval=max(maxval,numcnt[val[id][i]]);
            if(maxval>best){
                break;
            }
        }
        // for(int v=0;v<10;v++){
        //     maxval=max(maxval,numcnt[v]);
        // }
        if(maxval<best){
            tree[u].pos=i;
            best=maxval;
        }
    }

    for(int i=1;i<=tree[u].cnt;i++){
        int id=tree[u].id[i];
        int d=val[id][tree[u].pos];
        if(!tree[u].son[d]){
            tree[u].son[d]=++nodecnt;
        }
        int son=tree[u].son[d];
        tree[son].cnt++;
        tree[son].id[tree[son].cnt]=id;
    }
    for(int i=0;i<10;i++){
        if(tree[u].son[i]){
            build(tree[u].son[i],dep+1);
        }
    }
}

void prepare(){
    len[0]=1;
    val[0][0]=1;
    for(int i=1;i<=5982;i++){
        int carry=0;
        for(int j=0;j<len[i-1];j++){
            int x=val[i-1][j]*i+carry;
            val[i][j]=x%10;
            carry=x/10;
        }
        len[i]=len[i-1];
        while(carry){
            val[i][len[i]++]=carry%10;
            carry/=10;
        }
    }

    tree[++nodecnt].cnt=5982;
    for(int i=1;i<=5982;i++){
        tree[1].id[i]=i;
    }
    build(1,1);
}

int ask(int x){
    cout<<"? "<<x<<endl;
    int res;
    cin>>res;
    return res;
}

void solve(){
    int ans=0;
    int now=1;
    for(int i=1;i<=11;i++){
        if(tree[now].cnt==1){
            ans=tree[now].id[1];
            break;
        }
        int res=ask(tree[now].pos);
        now=tree[now].son[res];
    }
    cout<<"! "<<ans<<endl;
    string s;
    cin>>s;
}

int main()
{
    prepare();

    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}