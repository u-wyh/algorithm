// https://codeforces.com/problemset/problem/1776/I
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