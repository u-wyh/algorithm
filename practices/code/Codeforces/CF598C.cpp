// https://codeforces.com/problemset/problem/598/C
// 题意：给从原点出发的 n 个非零向量，方向互异。
// 找出无向夹角最小的一对向量，
// 输出任意一对满足条件的原输入编号。
// 数据范围：2 <= n <= 10^5，坐标绝对值 <= 10^4。
// x_i^2+y_i^2 > 0。
// 难度评分：2300（CF 官方）
// 算法标签：计算几何、极角排序
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5;

int n;
struct Point{
    double x,y,id;
};
Point p[MAXN];

int half(Point a){
    return ((a.y>0)||(a.y==0 && a.x>0))?-1:1;
}

double len(Point a){
    return sqrt(a.x*a.x+a.y*a.y);
}

double dot(Point a,Point b){
    return a.x*b.x+a.y*b.y;
}

double cross(Point a,Point b){
    return a.x*b.y-a.y*b.x;
}

bool cmp(Point a,Point b){
    int ha=half(a),hb=half(b);
    if(ha!=hb){
        return ha<hb;
    }
    return cross(a,b)>0;
}

int main()
{
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>p[i].x>>p[i].y;
        p[i].id=i;
    }
    sort(p+1,p+n+1,cmp);
    p[n+1]=p[1];

    // double ans=-2;
    // int x=0,y=0;
    // for(int i=1;i<=n;i++){
    //     if(cross(p[i],p[i+1])<0){
    //         continue;
    //     }
    //     double res=dot(p[i],p[i+1])/len(p[i])/len(p[i+1]);
    //     if(res>ans){
    //         x=p[i].id;
    //         y=p[i+1].id;
    //         ans=res;
    //     }
    // }
    // cout<<x<<' '<<y<<endl;
    Point ans;
    int x=0,y=0;

    for(int i=1;i<=n;i++){
        Point a=p[i],b=p[i+1];

        // 构造极角等于夹角的新向量
        Point res={dot(a,b),abs(cross(a,b)),0};

        if(i==1 || cmp(res,ans)){
            x=a.id;
            y=b.id;
            ans=res;
        }
    }

    cout<<x<<' '<<y<<endl;
    return 0;
}