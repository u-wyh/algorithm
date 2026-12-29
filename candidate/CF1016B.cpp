// https://codeforces.com/problemset/problem/1016/B
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3+5;

int n,m,k;
string s,t;
int nxt[MAXN];
int ans[MAXN];

void calcnext(){
    nxt[1]=0;
    for(int i=2,j=0;i<=m;i++){
        while(j>0 && t[i]!=t[j+1]){
            j=nxt[j];
        }
        if(t[i]==t[j+1]){
            j++;
        }
        nxt[i]=j;
    }
}

void kmp(){
    for(int i=1,j=0;i<=n;i++){
        while(j>0 && s[i]!=t[j+1]){
            j=nxt[j];
        }
        if(s[i]==t[j+1]){
            j++;
        }
        if(j==m){
            ans[i-m+1]=1;
            j=nxt[j];
        }
    }
}

int main()
{
    cin>>n>>m>>k;
    cin>>s>>t;
    s=" "+s;
    t=" "+t;

    calcnext();
    kmp();

    for(int i=1;i<=n;i++){
        // cout<<i<<":  "<<ans[i]<<endl;
        ans[i]+=ans[i-1];
    }

    for(int i=1;i<=k;i++){
        int l,r;
        cin>>l>>r;
        r=r+1-m;
        if(r<l){
            cout<<0<<endl;
        }
        else{
            cout<<(ans[r]-ans[l-1])<<endl;
        }
    }
    return 0;
}
