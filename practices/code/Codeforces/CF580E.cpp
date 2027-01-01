// https://codeforces.com/problemset/problem/580/E
// 题意：给长度 n 的数字串，m 次修改和 k 次询问。
// 1 l r c 将 [l,r] 内所有数字改为 c。
// 2 l r d 判断该区间是否具有周期 d，
// 即任意相距 d 的区间内字符是否都相同。
// 数据范围：1 <= n <= 10^5，m,k 为正整数。
// 1 <= m+k <= 10^5，1 <= l <= r <= n。
// 0 <= c <= 9，1 <= d <= r-l+1。
// 难度评分：2500（CF 官方）
// 算法标签：线段树、字符串哈希
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e5+5;
const int MOD1 = 998244353;
const int BASE1 = 499;
const int MOD2 = 1e9+7;
const int BASE2 = 131;

int n,m,k;
string s;
int p1[MAXN];
int p2[MAXN];
int sum1[MAXN];
int sum2[MAXN];

int h1[MAXN<<2];
int h2[MAXN<<2];
int tag[MAXN<<2];
int len[MAXN<<2];

void up(int i){
    h1[i]=(h1[i<<1]*p1[len[i<<1|1]]+h1[i<<1|1])%MOD1;
    h2[i]=(h2[i<<1]*p2[len[i<<1|1]]+h2[i<<1|1])%MOD2;
}

void build(int l,int r,int i){
    tag[i]=-1;
    len[i]=r-l+1;
    if(l==r){
        h1[i]=h2[i]=s[l]-'0'+1;
    }
    else{
        int mid=(l+r)>>1;
        build(l,mid,i<<1);
        build(mid+1,r,i<<1|1);
        up(i);
    }
}

void prepare(){
    p1[0]=p2[0]=1;
    sum1[0]=sum2[0]=1;
    for(int i=1;i<=n;i++){
        p1[i]=p1[i-1]*BASE1%MOD1;
        p2[i]=p2[i-1]*BASE2%MOD2;

        sum1[i]=(sum1[i-1]+p1[i])%MOD1;
        sum2[i]=(sum2[i-1]+p2[i])%MOD2;
    }

    s=" "+s;

    build(1,n,1);
}

void lazy(int i,int v){
    h1[i]=sum1[len[i]-1]*v%MOD1;
    h2[i]=sum2[len[i]-1]*v%MOD2;
    tag[i]=v;
}

void down(int i){
    if(tag[i]!=-1){
        lazy(i<<1,tag[i]);
        lazy(i<<1|1,tag[i]);
        tag[i]=-1;
    }
}

void update(int jobl,int jobr,int jobv,int l,int r,int i){
    if(jobl<=l && r<=jobr){
        lazy(i,jobv);
    }
    else{
        int mid=(l+r)>>1;
        down(i);
        if(jobl<=mid){
            update(jobl,jobr,jobv,l,mid,i<<1);
        }
        if(jobr>mid){
            update(jobl,jobr,jobv,mid+1,r,i<<1|1);
        }
        up(i);
    }
}

pair<int,int> query(int jobl,int jobr,int l,int r,int i){
    if(jobl<=l && r<=jobr){
        return {h1[i],h2[i]};
    }
    else{
        int mid=(l+r)>>1;
        down(i);
        pair<int,int> ans={0,0};
        if(jobl<=mid){
            pair<int,int>tmp=query(jobl,jobr,l,mid,i<<1);
            int length=max(0ll,min(jobr,r)-mid);
            ans.first=tmp.first*p1[length]%MOD1;
            ans.second=tmp.second*p2[length]%MOD2;
        }
        if(jobr>mid){
            pair<int,int>tmp=query(jobl,jobr,mid+1,r,i<<1|1);
            ans.first=(ans.first+tmp.first)%MOD1;
            ans.second=(ans.second+tmp.second)%MOD2;
        }
        return ans;
    }
}

int query(int jobl,int jobr){
    pair<int,int>ans=query(jobl,jobr,1,n,1);
    int res=ans.first*MOD2+ans.second;
    return res;
}

signed main()
{
    cin>>n>>m>>k>>s;

    prepare();

    for(int i=1;i<=m+k;i++){
        int op,l,r,d;
        cin>>op>>l>>r>>d;
        if(op==1){
            update(l,r,d+1,1,n,1);
        }
        else{
            if(d==r-l+1 || query(l,r-d)==query(l+d,r)){
                cout<<"YES"<<endl;
            }
            else{
                cout<<"NO"<<endl;
            }
        }
    }
    return 0;
}
