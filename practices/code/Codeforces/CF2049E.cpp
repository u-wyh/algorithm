// https://codeforces.com/problemset/problem/2049/E
// 题意：隐藏长度 n 的 01 数组，恰有一个 1。
// 询问区间和，区间长度达到 k 时返回反值。
// 求隐藏的阈值 k。
// 数据范围：1 <= T <= 500，4 <= n <= 2^30。
// n 为 2 的幂，2 <= k < n。
// 每组最多 33 次询问。
// 难度评分：2400（CF 官方）
// 算法标签：交互题、二分查找
#include<bits/stdc++.h>
using namespace std;

int n;

int ask(int l,int r){
    cout<<"? "<<l<<' '<<r<<endl;
    int res;
    cin>>res;
    return res;
}

bool check(int op,int len){
    int flag=(len>(n/2));
    if(op==1){
        if(flag){
            if(ask(1,len)==0){
                return true;
            }
            else{
                return false;
            }
        }
        else{
            if(ask(n-len+1,n)==1){
                return true;
            }
            else{
                return false;
            }
        }
    }
    else{
        if(flag){
            if(ask(n-len+1,n)==0){
                return true;
            }
            else{
                return false;
            }
        }
        else{
            if(ask(1,len)==1){
                return true;
            }
            else{
                return false;
            }            
        }
    }
}

void solve(){
    cin>>n;
    int a=ask(1,n/4);
    int b=ask(n/4+1,n/2);
    int op=(a^b);

    int l=2,r=n-1,ans=l;
    while(l<=r){
        int mid=(l+r)>>1;
        if(check(op,mid)){
            ans=mid;
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    cout<<"! "<<ans<<endl;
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