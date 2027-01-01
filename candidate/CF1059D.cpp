// https://codeforces.com/problemset/problem/1059/D
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5;
const double eps = 1e-8;
const double INF = 1e15;

int n;
struct Point{
    double x,y;
};
Point p[MAXN];

bool check(double r){
    double lt=-INF,rt=INF;
    for(int i=1;i<=n;i++){
        double x=p[i].x;
        double y=p[i].y;
        if(y>2*r){
            return false;
        }
        // double d=sqrt(r*r-(y-r)*(y-r));
        double d=sqrt(y*(2*r-y));
        double l=x-d;
        double r=x+d;
        lt=max(l,lt),rt=min(r,rt);
        if(lt>rt){
            return false;
        }
    }
    return true;
}

int main()
{
    bool flag1=false,flag2=false;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>p[i].x>>p[i].y;
        if(p[i].y>0){
            flag1=true;
        }
        if(p[i].y<0){
            flag2=true;
        }
    }

    if(flag1 && flag2){
        cout<<-1<<endl;
        return 0;
    }

    if(flag2){
        for(int i=1;i<=n;i++){
            p[i].y=-p[i].y;
        }
    }

    double l=0,r=INF;
    for(int i=1;i<=100;i++){
        double mid=(l+r)/2;
        if(check(mid)){
            r=mid-eps;
        }
        else{
            l=mid+eps;
        }
    }
    cout<<fixed<<setprecision(8)<<l<<endl;
    return 0;
}