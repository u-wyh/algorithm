// https://codeforces.com/problemset/problem/1902/E
#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
const int BASE = 499;
const int MAXN = 1e6+5;

int n;
string s[MAXN];
int len[MAXN];
unordered_map<ull,int>mp;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    int all=0;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        len[i]=s[i].length();
        all+=len[i];
        ull now=0;
        for(int j=0;j<len[i];j++){
            now=now*BASE+s[i][j]-'a'+1;
            mp[now]++;
        }
    }

    long long ans=0;
    for(int i=1;i<=n;i++){
        ull now=0;
        long long res=1ll*n*len[i]+all;
        for(int j=len[i]-1;j>=0;j--){
            now=now*BASE+s[i][j]-'a'+1;
            auto it=mp.find(now);
            if(it==mp.end()){
                break;
            }
            res-=2ll*it->second;
        }
        ans+=res;
    }
    cout<<ans<<endl;
    return 0;
}