// https://codeforces.com/problemset/problem/1016/E
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 2e5+5;

int sy,lx,rx;
int n,m;
struct node{
    int l,r;
};
node nums[MAXN];
int sum[MAXN];

int calc1(int d,int k){
    int l=1,r=n,ans=0;
    while(l<=r){
        int mid=(l+r)>>1;
        if(nums[mid].r*k>=d){
            ans=mid;
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    return ans;
}

int calc2(int d,int k){
    int l=1,r=n,ans=n+1;
    while(l<=r){
        int mid=(l+r)>>1;
        if(nums[mid].l*k>d){
            ans=mid;
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    return ans-1;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>sy>>lx>>rx;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>nums[i].l>>nums[i].r;
    }

    // 空隙长度前缀和
    for(int i=2;i<=n;i++){
        sum[i]=sum[i-1]+nums[i].l-nums[i-1].r;
    }

    cin>>m;
    for(int i=1;i<=m;i++){
        int x,y;
        cin>>x>>y;

        // 所有横坐标放大k倍
        int k=y-sy;
        int l=lx*y-x*sy;
        int r=rx*y-x*sy;

        int lt=calc1(l,k);
        int rt=calc2(r,k);

        if(lt==0 || rt==0 || lt>rt){
            cout<<0<<'\n';
            continue;
        }

        // 中间的空隙
        int ans=(sum[rt]-sum[lt])*k;

        // 两端的空隙
        ans+=max(0LL,nums[lt].l*k-l);
        ans+=max(0LL,r-nums[rt].r*k);

        // 放大k倍后的遮挡长度
        ans=r-l-ans;

        cout<<fixed<<setprecision(12)
            <<(long double)ans/y<<'\n';
    }
    return 0;
}