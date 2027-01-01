// https://codeforces.com/problemset/problem/271/D
// 题意：给小写串 s、26 个字母的好坏标记和 k。
// 最多含 k 个坏字母的子串是好子串。
// 求不同好子串的数量，相同内容只计一次。
// 数据范围：1 <= len(s) <= 1500，
// 0 <= k <= len(s)。
// 标记长度为 26，仅含 0 和 1。
// 难度评分：1800（CF 官方）
// 算法标签：字符串哈希、枚举
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1505;
const int BASE1 = 499;
const int MOD1 = 998244353;
const int BASE2 = 131;
const int MOD2 = 1e9+7;

int n;
string s;
int val[MAXN];
int limit;

int p1[MAXN];
int h1[MAXN];
int p2[MAXN];
int h2[MAXN];

set<pair<int,int>>st;

void prepare(int *p,int *h,int BASE,int MOD){
    p[0]=1;
    for(int i=1;i<=n;i++){
        p[i]=(p[i-1]*BASE)%MOD;
    }
    h[0]=s[0]-'a'+1;
    for(int i=1;i<n;i++){
        h[i]=(h[i-1]*BASE+ s[i]-'a'+1)%MOD;
    }
}

int gethash(int l,int r,int *p,int *h,int MOD){
    int ans=h[r];
    if(l!=0){
        ans-=h[l-1]*p[r-l+1];
    }
    ans=(ans%MOD+MOD)%MOD;
    return ans;
}

signed main()
{
    cin>>s;
    n=s.length();
    for(int i=0;i<26;i++){
        char c;
        cin>>c;
        val[i]=c-'0';
        val[i]=1-val[i];
    }
    cin>>limit;

    prepare(p1,h1,BASE1,MOD1);
    prepare(p2,h2,BASE2,MOD2);

    int ans=0;
    for(int l=0;l<n;l++){
        int now=0;
        for(int r=l;r<n;r++){
            int path=s[r]-'a';
            now+=val[path];
            if(now>limit){
                break;
            }

            int val1=gethash(l,r,p1,h1,MOD1);
            int val2=gethash(l,r,p2,h2,MOD2);
            if(st.count({val1,val2})){
                continue;
            }
            else{
                st.insert({val1,val2});
                ans++;
            }
        }
    }
    cout<<ans<<endl;
    return 0;
}
