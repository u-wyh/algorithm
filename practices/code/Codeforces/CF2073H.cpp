// https://codeforces.com/problemset/problem/2073/H
// 题意：一排 n 朵花，每朵为百合或玫瑰。
// l_j 为前 j 朵百合数，r_j 为其余玫瑰数。
// 可询问一朵花的种类或 l_j*r_j，
// 求任意使 l_k=r_k 的分界 k，保证有解。
// 数据范围：1 <= T,n <= 100，0 <= k <= n。
// 每组两类询问合计不超过 10 次。
// 难度评分：1900（估算）
// 算法标签：交互题、二分查找
#include<bits/stdc++.h>
using namespace std;

int n;

string ask1(int x){
    cout<<"type "<<x<<endl;
    string res;
    cin>>res;
    return res;
}

int ask2(int p){
    if(p<=0 || p>n){
        return 0;
    }
    cout<<"multi "<<p<<endl;
    int res;
    cin>>res;
    return res;
}

void solve(){
    cin>>n;
    int l=0,r=n+1;
    while(l+1<r){
        int mid=(l+r)>>1;
        if(ask1(mid)=="lily"){
            r=mid;
        }
        else{
            l=mid;
        }
    }
    int ans=l+ask2(l+1)-ask2(l-1);
    cout<<"answer "<<ans<<endl;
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
