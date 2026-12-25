// https://codeforces.com/problemset/problem/2073/H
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
