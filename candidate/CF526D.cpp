// https://codeforces.com/problemset/problem/526/D
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6+5;

int n,k;
string s;
int nxt[MAXN];

void calcnext(){
    nxt[1]=0;
    for(int i=2,j=0;i<=n;i++){
        while(j && s[i]!=s[j+1]){
            j=nxt[j];
        }

        if(s[i]==s[j+1]){
            j++;
        }

        nxt[i]=j;
    }
}

void solve(){
    s=" "+s;
    calcnext();
    for(int i=1;i<=n;i++){
        // cout<<i<<":  "<<nxt[i]<<endl;
        int p=i-nxt[i];
        int x=i/k/p*p;
        if(x*(k+1)>=i){
            cout<<1;
        }
        else{
            cout<<0;
        }
    }
}

int main()
{
    cin>>n>>k>>s;
    if(k==1){
        for(int i=1;i<=n;i++){
            cout<<1;
        }
    }
    else{
        solve();
    }
    return 0;
}
