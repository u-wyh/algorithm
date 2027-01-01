// https://www.luogu.com.cn/problem/P13449
// 题意：给 n 个互不重合的平面整点。
// 选任意三个点，使三角形周长最小，允许共线。
// 输出 Case #组号: 最小周长，误差 <= 10^-5。
// 数据范围：1 <= T <= 15，3 <= n <= 10^6。
// 0 <= x_i,y_i <= 10^9。
// 难度评分：2600（估算）
// 算法标签：计算几何、分治
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e6+5;
const double INF = 1e30;

int n;
double ans;

struct Point{
    int x,y;
};
Point p[MAXN];
Point q[MAXN];
Point tmp[MAXN];
int cnt;

bool cmpx(Point a,Point b){
    if(a.x!=b.x){
        return a.x<b.x;
    }
    return a.y<b.y;
}

bool cmpy(Point a,Point b){
    return a.y<b.y;
}

double dis(Point a,Point b){
    int dx=a.x-b.x;
    int dy=a.y-b.y;
    return sqrt(dx*dx+dy*dy);
}

double calc(Point a,Point b,Point c){
    return dis(a,b)+dis(a,c)+dis(b,c);
}

void solve(int l,int r){
    if(r-l+1<=5){
        for(int i=l;i<=r;i++){
            for(int j=i+1;j<=r;j++){
                for(int k=j+1;k<=r;k++){
                    ans=min(ans,calc(p[i],p[j],p[k]));
                }
            }
        }
        sort(p+l,p+r+1,cmpy);
        return ;
    }

    int mid=(l+r)>>1;
    int midx=p[mid].x;

    solve(l,mid);
    solve(mid+1,r);

    // sort(p+l,p+r+1,cmpy);
    int i=l,j=mid+1,k=l;
    while(i<=mid && j<=r){
        if(p[i].y<=p[j].y){
            tmp[k++]=p[i++];
        }
        else{
            tmp[k++]=p[j++];
        }
    }
    while(i<=mid){
        tmp[k++]=p[i++];
    }
    while(j<=r){
        tmp[k++]=p[j++];
    }
    for(int i=l;i<=r;i++){
        p[i]=tmp[i];
    }
    
    int cnt=0;
    for(int i=l;i<=r;i++){
        if(abs(p[i].x-midx)<ans/2){
            q[++cnt]=p[i];
        }
    }
    for(int i=1;i<=cnt;i++){
        for(int j=i+1;j<=cnt;j++){
            if(q[j].y-q[i].y>=ans/2){
                break;
            }
            double a=dis(q[i],q[j]);
            if(a>=ans/2){
                continue;
            }
            for(int k=j+1;k<=cnt;k++){
                if(q[k].y-q[i].y>=ans/2){
                    break;
                }
                double b=dis(q[i],q[k]);
                if(b>=ans/2){
                    continue;
                }
                double c=dis(q[j],q[k]);
                ans=min(ans,a+b+c);
            }
        }
    }
}

signed main()
{
    int T;
    cin>>T;
    for(int t=1;t<=T;t++){
        cin>>n;
        for(int i=1;i<=n;i++){
            cin>>p[i].x>>p[i].y;
        }

        ans=INF;
        sort(p+1,p+n+1,cmpx);
        solve(1,n);
        
        cout<<"Case #"<<t<<": "<<fixed<<setprecision(10)<<ans<<endl;
    }
    return 0;
}
