// https://codeforces.com/problemset/problem/1617/D2
// 题意：n 名玩家分为船员与内鬼。
// 询问三个不同编号，内鬼占多数返回 0，
// 船员占多数返回 1。求所有内鬼的编号及数量。
// 数据范围：1 <= T <= 100，6 <= n < 10^4。
// n 为 3 的倍数，内鬼数 k 满足 n/3 < k < 2n/3。
// 所有测试的 n 之和 <= 2*10^4。
// 每组最多 n+6 次询问。
// 难度评分：2400（CF 官方）
// 算法标签：交互题、构造
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e4+5;

int n;
int val[MAXN];
int ans[MAXN];
int tmp[MAXN];
int x,y;

int ask(int x,int y,int z){
    cout<<"? "<<x<<' '<<y<<' '<<z<<endl;
    int res;
    cin>>res;
    return res;
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i+=3){
        tmp[i]=ask(i,i+1,i+2);
    }
    int a,b,c,d,e,f;
    for(int i=1;i<=n;i+=3){
        if(tmp[i]==1){
            d=i,e=i+1,f=i+2;
            break;
        }
    }
    for(int i=1;i<=n;i+=3){
        if(tmp[i]==0){
            a=i,b=i+1,c=i+2;
            break;
        }
    }

    if(ask(b,c,d)==1){
        x=a,y=d;
    }
    else{
        if(ask(c,d,e)==0){
            x=c,y=f;
        }
        else{
            x=b,y=e;
        }
    }

    for(int i=1;i<=n;i+=3){
        if(tmp[i]==0){
            ans[i]=ans[i+1]=ans[i+2]=0;
            int res1=ask(i,i+1,y);
            int res2=ask(i+1,i+2,y);
            if(res1==0 && res2==0){
                continue;
            }
            else if(res1==1 && res2==1){
                ans[i+1]=1;
            }
            else if(res1==1 && res2==0){
                ans[i]=1;
            }
            else{
                ans[i+2]=1;
            }
        }
        else{
            ans[i]=ans[i+1]=ans[i+2]=1;
            int res1=ask(i,i+1,x);
            int res2=ask(i+1,i+2,x);
            if(res1==1 && res2==1){
                continue;
            }
            else if(res1==0 && res2==0){
                ans[i+1]=0;
            }
            else if(res1==0 && res2==1){
                ans[i]=0;
            }
            else{
                ans[i+2]=0;
            }
        }
    }

    int cnt=0;
    for(int i=1;i<=n;i++){
        if(ans[i]==0){
            cnt++;
        }
    }
    cout<<"! "<<cnt;
    for(int i=1;i<=n;i++){
        if(ans[i]==0){
            cout<<' '<<i;
        }
    }
    cout<<endl;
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
