// https://codeforces.com/problemset/problem/631/D
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 2e5+5;

int n,m;

struct node{
    int l,c;
};
node s[MAXN];
int cnts;
node t[MAXN];
int cntt;
node tmp[MAXN];
int cnte;

int nxt[MAXN];

bool operator==(node a,node b){
    if(a.c==b.c &&a.l==b.l){
        return true;
    }
    return false;
}

void calcnext(){
    nxt[1]=0;
    for(int i=2,j=0;i<=cnte;i++){
        if(j && !(tmp[i]==tmp[j+1])){
            j=nxt[j];
        }

        if(tmp[i]==tmp[j+1]){
            j++;
        }

        nxt[i]=j;
    }
}

int kmp(){
    s[cnts+1]={0,0};
    int ans=0;
    for(int i=1,j=0;i<=cnts;i++){
        while(j && !(s[i]==tmp[j+1])){
            j=nxt[j];
        }
        if(s[i]==tmp[j+1]){
            j++;
        }
        if(j==cnte){
            if(s[i-cnte].c==t[1].c && s[i-cnte].l>=t[1].l && s[i+1].c==t[cntt].c && s[i+1].l>=t[cntt].l){
                ans++;
            }
            j=nxt[j];
        }
    }
    return ans;
}

signed main()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        int v;
        char c;
        cin>>v>>c>>c;
        s[i]={v,c-'a'+1};
    }
    for(int i=1;i<=m;i++){
        int v;
        char c;
        cin>>v>>c>>c;
        t[i]={v,c-'a'+1};
    }

    for(int i=1;i<=n;i++){
        if(s[i].c!=s[cnts].c){
            s[++cnts]=s[i];
        }
        else{
            s[cnts].l+=s[i].l;
        }
    }
    for(int i=1;i<=m;i++){
        if(t[i].c!=t[cntt].c){
            t[++cntt]=t[i];
        }
        else{
            t[cntt].l+=t[i].l;
        }
    }

    int ans=0;
    if(cntt==1){
        for(int i=1;i<=cnts;i++){
            if(s[i].c==t[1].c){
                ans+=max(0ll,s[i].l-t[1].l+1);
            }
        }
    }
    else if(cntt==2){
        for(int i=1;i<cnts;i++){
            if((s[i].c==t[1].c && s[i].l>=t[1].l) && (s[i+1].c==t[2].c && s[i+1].l>=t[2].l)){
                ans++;
            }
        }
    }
    else{
        for(int i=2;i<cntt;i++){
            tmp[++cnte]=t[i];
        }
        calcnext();
        ans=kmp();
    }

    cout<<ans<<endl;

    return 0;
}