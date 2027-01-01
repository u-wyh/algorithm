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
const int BASE = 499;

int n;
string s;
int val[MAXN];
int limit;

int p[MAXN];
int h[MAXN];

unordered_set<int>st;

void prepare(){
    p[0]=1;
    for(int i=1;i<=n;i++){
        p[i]=(p[i-1]*BASE);
    }
    h[0]=s[0]-'a'+1;
    for(int i=1;i<n;i++){
        h[i]=(h[i-1]*BASE+ s[i]-'a'+1);
    }
}

int gethash(int l,int r){
    int ans=h[r];
    if(l!=0){
        ans-=h[l-1]*p[r-l+1];
    }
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

    prepare();

    int ans=0;
    for(int l=0;l<n;l++){
        int now=0;
        for(int r=l;r<n;r++){
            int path=s[r]-'a';
            now+=val[path];
            if(now>limit){
                break;
            }

            int val=gethash(l,r);
            if(st.count(val)){
                continue;
            }
            else{
                st.insert(val);
                ans++;
            }
        }
    }
    cout<<ans<<endl;
    return 0;
}
