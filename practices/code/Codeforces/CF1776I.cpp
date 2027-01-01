// https://codeforces.com/problemset/problem/1776/I
// 题意：给严格凸多边形，两人轮流切掉一个顶点
// 与两个相邻顶点组成的三角形。
// 选择扮演其中一人并交互选点，
// 保证自己吃掉的面积不超过总面积一半。
// 数据范围：4 <= n <= 100，点按逆时针给出。
// -10^6 <= x_i,y_i <= 10^6。
// 难度评分：2500（CF 官方）
// 算法标签：交互题、贪心、计算几何
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e16;
const int MAXN = 105;

int n;
int vis[MAXN];

struct Point{
    int x,y;
};
Point p[MAXN];

Point operator-(Point a,Point b){
    return {a.x-b.x,a.y-b.y};
}

int cross(Point a,Point b){
    return a.x*b.y-a.y*b.x;
}

signed main()
{
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>p[i].x>>p[i].y;
    }

    int st=1;
    if(n%2==1){
        cout<<"Beatrice"<<endl;
        int res;
        cin>>res;
        vis[res]=true;
        st=2;
    }
    else{
        cout<<"Alberto"<<endl;
    }

    for(int i=st;i<=n-3;i+=2){
        int maxval=INF;
        int best=0;
        for(int j=1;j<=n;j++){
            if(vis[j]){
                continue;
            }
            int pre=(j==1?n:j-1);
            while(vis[pre]){
                pre=(pre==1?n:pre-1);
            }

            int suf=j%n+1;
            while(vis[suf]){
                suf=suf%n+1;
            }

            int area=abs(cross(p[j]-p[pre],p[j]-p[suf]));

            if(area<maxval){
                maxval=area;
                best=j;
            }
        }
        cout<<best<<endl;
        int res;
        cin>>res;
        vis[res]=true,vis[best]=true;
    }
    return 0;
}