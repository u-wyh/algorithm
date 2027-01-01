// https://codeforces.com/problemset/problem/1016/E
// 题意：光源沿 y=s_y 从 (a,s_y) 匀速移到 (b,s_y)。
// x 轴上有 n 条互不相交、互不接触的栅栏。
// 每次给点 (x,y)，连接光源与该点的线段
// 碰到栅栏时为阴影，求该点处于阴影的总时间。
// 数据范围：-10^9 <= s_y < 0，
// 1 <= a < b <= 10^9。
// 1 <= n,q <= 2*10^5，光源速度为 1。
// 1 <= l_i < r_i <= 10^9，按位置递增。
// 相邻栅栏满足 r_(i-1) < l_i。
// 1 <= x,y <= 10^9，误差 <= 10^-6。
// 难度评分：2400（CF 官方）
// 算法标签：计算几何、二分查找、前缀和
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