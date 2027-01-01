// https://codeforces.com/problemset/problem/1401/E
// 题意：在边长 10^6 的正方形中画 n 条水平线段
// 与 m 条竖直线段，每条至少接触一条边界。
// 求正方形被这些线段划分成多少块。
// 数据范围：0 <= n,m <= 10^5。
// 水平线段 0 < y < 10^6，
// 0 <= lx < rx <= 10^6。
// 竖直线段 0 < x < 10^6，
// 0 <= ly < ry <= 10^6，无共线线段。
// 难度评分：2400（CF 官方）
// 算法标签：扫描线、树状数组
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e6+5;

int n,m;
struct node{
    int op,x,l,r;
};
node nums[MAXN*2];
int cnt;

int tree[MAXN];

bool cmp(node a,node b){
    if(a.x!=b.x){
        return a.x<b.x;
    }
    return a.op<b.op;
}

int lowbit(int x){
    return x&-x;
}

void add(int x,int v){
    while(x<=1000000){
        tree[x]+=v;
        x+=lowbit(x);
    }
}

int query(int x){
    int ans=0;
    while(x>0){
        ans+=tree[x];
        x-=lowbit(x);
    }
    return ans;
}

signed main()
{
    int ans=1;
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        int y,l,r;
        cin>>y>>l>>r;
        if(l==0 && r==1000000){
            ans++;
        }
        nums[++cnt]={1,l,y,y};
        nums[++cnt]={3,r,y,y};
    }
    for(int i=1;i<=m;i++){
        int x,l,r;
        cin>>x>>l>>r;
        if(l==0 && r==1000000){
            ans++;
        }
        nums[++cnt]={2,x,l,r};
    }

    sort(nums+1,nums+cnt+1,cmp);

    for(int i=1;i<=cnt;i++){
        if(nums[i].op==1){
            add(nums[i].l,1);
        }
        else if(nums[i].op==2){
            ans+=query(nums[i].r)-query(nums[i].l-1);
        }
        else{
            add(nums[i].l,-1);
        }
    }
    cout<<ans<<endl;
    return 0;
}