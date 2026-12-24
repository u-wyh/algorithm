// https://codeforces.com/problemset/problem/271/D
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1505;
const int MAXM = MAXN*MAXN/2;

int nodecnt;
int trie[MAXM][26];
string s;
int val[MAXN];
int limit;

int main()
{
    cin>>s;
    for(int i=0;i<26;i++){
        char c;
        cin>>c;
        val[i]=c-'0';
        val[i]=1-val[i];
    }

    cin>>limit;
    int n=s.length();
    for(int l=0;l<n;l++){
        int now=0;
        int cur=0;
        for(int r=l;r<n;r++){
            int path=s[r]-'a';
            now+=val[path];
            if(now>limit){
                break;
            }

            if(trie[cur][path]==0){
                trie[cur][path]=++nodecnt;
            }
            cur=trie[cur][path];
        }
    }
    cout<<nodecnt<<endl;
    return 0;
}
