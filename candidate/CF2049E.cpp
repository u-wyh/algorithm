// https://codeforces.com/problemset/problem/2049/E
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