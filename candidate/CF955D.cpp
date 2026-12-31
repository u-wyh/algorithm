// https://codeforces.com/problemset/problem/955/D
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e5+5;
const int INF = 1e9;

int n,m,k;
string s;
string t;

int nxt[MAXN];
int lt[MAXN];
int rt[MAXN];

void calcnext(){
    nxt[1]=0;
    for(int i=2,j=0;i<=m;i++){
        while(j && t[i]!=t[j+1]){
            j=nxt[j];
        }

        if(t[i]==t[j+1]){
            j++;
        }

        nxt[i]=j;
    }
}

int kmp(int *a){
    calcnext();

    for(int i=0;i<=m;i++){
        a[i]=INF;
    }
    int pos=0;
    for(int i=1,j=0;i<=n;i++){
        while(j && s[i]!=t[j+1]){
            j=nxt[j];
        }

        if(s[i]==t[j+1]){
            j++;
        }
        if(i>=k){
            a[j]=min(a[j],i);
        }
        if(j==m){
            pos=i;
            j=nxt[j];
        }
    }

    for(int i=m;i>=1;i--){
        a[nxt[i]]=min(a[nxt[i]],a[i]);
    }
    return pos;
}

int main()
{
    cin>>n>>m>>k>>s>>t;
    s=" "+s;
    t=" "+t;

    int pos=kmp(lt);
    if(pos){
        int x=max(1,pos-2*k+1);
        cout<<"Yes"<<endl;
        cout<<x<<' '<<x+k<<endl;
        return 0;
    }

    reverse(s.begin()+1,s.end());
    reverse(t.begin()+1,t.end());
    kmp(rt);

    for(int i=1;i<=m;i++){
        if(rt[i]==INF){
            rt[i]=-INF;
        }
        else{
            rt[i]=n-rt[i]+1;
        }
    }

    for(int i=1;i<m;i++){
        if(i>k || m-i>k){
            continue;
        }

        if(lt[i]<rt[m-i]){
            cout<<"Yes\n";
            cout<<lt[i]-k+1<<" "<<rt[m-i]<<'\n';
            return 0;
        }
    }

    cout<<"No\n";
    return 0;
}