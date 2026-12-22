// https://codeforces.com/problemset/problem/1666/I
#include<bits/stdc++.h>
using namespace std;

int n,m;
int x1,x2,y1,y2;

int ask(int op,int x,int y){
    if(op==1){
        cout<<"DIG "<<x<<' '<<y<<endl;
    }
    else{
        cout<<"SCAN "<<x<<' '<<y<<endl;
    }
    int res;
    cin>>res;
    return res;
}

void solve(){
    cin>>n>>m;
    int res1=ask(2,1,1);
    int res2=ask(2,n,1);
    int sumy=(res1+res2+6-2*n)/2;
    int sumx=res1+4-sumy;
    int midx=sumx/2;
    int midy=sumy/2;
    int disx=ask(2,midx,1);
    int disy=ask(2,1,midy);

    disx-=(sumy-2);
    disy-=(sumx-2);

    for(int d=0;d<=midx;d++){
        x1=midx-d,x2=disx-d+midx;
        if(x1>=1 && x1<=n && x2>=1 && x2<=n && x1+x2==sumx){
            break;
        }
    }
    for(int d=0;d<=midy;d++){
        y1=midy-d,y2=disy-d+midy;
        if(y1>=1 && y1<=m && y2>=1 && y2<=m && y1+y2==sumy){
            break;
        }
    }

    if(ask(1,x1,y1)){
        ask(1,x2,y2);
    }
    else{
        ask(1,x2,y1);
        ask(1,x1,y2);
    }
}

int main()
{
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}