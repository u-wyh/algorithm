// https://codeforces.com/problemset/problem/166/B
// 题意：给两个按顺时针列出顶点的非退化多边形 A,B。
// A 严格凸，B 无自交和自接触。
// 判断 B 是否完全严格位于 A 的内部，
// 任何点都不能在 A 的边界上，输出 YES 或 NO。
// 数据范围：3 <= n <= 10^5，3 <= m <= 2*10^4。
// 坐标绝对值 <= 10^9，连续三点不共线。
// 难度评分：2100（CF 官方）
// 算法标签：计算几何、二分查找
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e5+5;
const int MAXM = 2e4+5;

struct Point{
    int x,y;
};
int n;
Point p1[MAXN];
int m;
Point p2[MAXM];

Point up[MAXN];
int cntu;
Point dn[MAXN];
int cntd;

int cross(Point a, Point b, Point c){
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool check(Point p){
    if(p.x<=up[1].x || p.x>=up[cntu].x){
        return false;
    }
    int l=1,r=cntu;
    while(l+1<r){
        int mid=(l+r)>>1;
        if(up[mid].x>=p.x){
            r=mid;
        }
        else{
            l=mid;
        }
    }
    if(cross(up[l],up[r],p)>=0){
        return false;
    }
    // if((p.x-up[l].x)/(up[r].x-up[l].x)*(up[r].y-up[l].y)+up[l].y<=p.y){
    //     return false;
    // }
    l=1,r=cntd;
    while(l+1<r){
        int mid=(l+r)>>1;
        if(dn[mid].x>=p.x){
            r=mid;
        }
        else{
            l=mid;
        }
    }
    if(cross(dn[l],dn[r],p)<=0){
        return false;
    }
    // if((p.x-dn[l].x)/(dn[r].x-dn[l].x)*(dn[r].y-dn[l].y)+dn[l].y>=p.y){
    //     return false;
    // }
    return true;
}

signed main()
{
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>p1[i].x>>p1[i].y;
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>p2[i].x>>p2[i].y;
    }

    int st=1,en=1;
    for(int i=2;i<=n;i++){
        if(p1[i].x<p1[st].x || (p1[i].x==p1[st].x && p1[i].y>p1[st].y)){
            st=i;
        }
        if(p1[i].x>p1[en].x || (p1[i].x==p1[en].x && p1[i].y>p1[en].y)){
            en=i;
        }
    }

    for(int i=st;i!=en;){
        up[++cntu]=p1[i];
        i=i%n+1;
    }
    up[++cntu]=p1[en];

    for(int i=st;i!=en;){
        dn[++cntd]=p1[i];
        i=(i-2+n)%n+1;
    }
    dn[++cntd]=p1[en];

    for(int i=1;i<=m;i++){
        if(!check(p2[i])){
            cout<<"NO"<<endl;
            return 0;
        }
    }
    cout<<"YES"<<endl;
    return 0;
}