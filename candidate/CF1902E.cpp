// https://codeforces.com/problemset/problem/1902/E
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6+5;

int n;
string s[MAXN];

int cntt;
int trie[MAXN][26];
int pass[MAXN];

void insert(string s){
    int cur=0;
    for(int i=0;i<s.length();i++){
        int path=s[i]-'a';
        if(trie[cur][path]==0){
            trie[cur][path]=++cntt;
        }
        cur=trie[cur][path];
        pass[cur]++;
    }
}

int main()
{
    cin>>n;
    int all=0;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        insert(s[i]);
        all+=s[i].length();
    }

    long long ans=0;
    for(int i=1;i<=n;i++){
        int len=s[i].length();
        int cur=0;
        long long res=1ll*len*n+all;
        for(int j=len-1;j>=0;j--){
            int path=s[i][j]-'a';
            cur=trie[cur][path];
            if(cur){
                res-=2ll*pass[cur];
            }
            else{
                break;
            }
        }
        ans+=res;
    }
    cout<<ans<<endl;
    return 0;
}
