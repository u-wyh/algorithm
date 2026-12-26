// https://codeforces.com/problemset/problem/1327/G
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXS = 14;
const int MAXN = 1e3+5;
const int MAXM = 1<<14;
const int INF = 1e15;

int cntt;
int trie[MAXN][26];
int fail[MAXN];
int val[MAXN];

string t;
int cnt;
int pos[15];
string s[16];
int onecnt[MAXM];

int dp[MAXM][MAXN];

int to[16][MAXN];
int gain[16][MAXN];

void insert(string s,int v){
    int cur=0;
    for(int i=0;i<s.length();i++){
        int path=s[i]-'a';
        if(trie[cur][path]==0){
            trie[cur][path]=++cntt;
        }
        cur=trie[cur][path];
    }
    val[cur]+=v;
}

void setfail(){
    queue<int>q;
    for(int i=0;i<26;i++){
        if(trie[0][i]){
            q.push(trie[0][i]);
        }
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        val[u]+=val[fail[u]];
        for(int i=0;i<26;i++){
            if(trie[u][i]==0){
                trie[u][i]=trie[fail[u]][i];
            }
            else{
                fail[trie[u][i]]=trie[fail[u]][i];
                q.push(trie[u][i]);
            }
        }
    }
}

int lowbit(int x){
    return x&-x;
}

signed main()
{
    int k;
    cin>>k;
    for(int i=1;i<=k;i++){
        string s;
        int c;
        cin>>s>>c;
        insert(s,c);
    }
    setfail();

    cin>>t;
    int len=t.length();
    int last=0;
    for(int i=0;i<len;i++){
        if(t[i]=='?'){
            s[++cnt]=t.substr(last,i-last);
            pos[cnt]=i;
            last=i+1;
        }
    }
    s[++cnt]=t.substr(last);

    // for(int i=1;i<=cnt;i++){
    //     cout<<i<<' '<<s[i]<<endl;
    // }

    for(int i=1;i<=cnt;i++){
        int len=s[i].length();
        for(int u=0;u<=cntt;u++){
            int cur=u;
            for(int j=0;j<len;j++){
                cur=trie[cur][s[i][j]-'a'];
                gain[i][u]+=val[cur];
            }
            to[i][u]=cur;
        }
    }


    for(int i=1;i<MAXM;i++){
        onecnt[i]=onecnt[i>>1]+(i&1);
    }
    for(int i=0;i<MAXM;i++){
        for(int j=0;j<=cntt;j++){
            dp[i][j]=-INF;
        }
    }
    dp[0][0]=0;

    for(int s=1;s<MAXM;s++){
        for(int i=0;i<14;i++){
            if(s&(1<<i)){
                int sta=s-(1<<i);
                for(int u=0;u<=cntt;u++){
                    if(dp[sta][u]==-INF){
                        continue;
                    }
                    int now=to[onecnt[sta]+1][u];
                    now=trie[now][i];
                    int res=dp[sta][u]+gain[onecnt[sta]+1][u];
                    res+=val[now];

                    dp[s][now]=max(dp[s][now],res);
                }
            }
        }
    }
    int ans=-INF;
    for(int s=0;s<MAXM;s++){
        if(onecnt[s]!=cnt-1){
            continue;
        }
        for(int i=0;i<=cntt;i++){
            ans=max(ans,dp[s][i]+gain[cnt][i]);
        }        
    }
    cout<<ans<<endl;
    return 0;
}