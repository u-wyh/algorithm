// https://codeforces.com/problemset/problem/1902/E
// 题意：给 n 个小写字符串。对有序对 (a,b)，
// 若 a 末字符与 b 首字符相同，反复删除它们，
// 直到有一串为空或字符不同，再拼接剩余串。
// 求所有 n^2 个有序对所得字符串长度之和。
// 数据范围：1 <= n <= 10^6，字符串非空。
// 所有字符串总长 <= 10^6。
// 难度评分：1900（CF 官方）
// 算法标签：字符串哈希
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