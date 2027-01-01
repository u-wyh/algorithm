// https://codeforces.com/problemset/problem/1200/E
// 题意：给 n 个单词，从左到右依次合并。
// 合并时删掉后一个单词与当前串后缀
// 相同的最长前缀，再拼接剩余部分。
// 输出全部合并后的字符串。
// 数据范围：1 <= n <= 10^5，单词总长 <= 10^6。
// 单词非空，含大小写字母及数字。
// 难度评分：2000（CF 官方）
// 算法标签：字符串哈希、贪心
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e6+5;
const int MOD1 = 1e9+7;
const int MOD2 = 1e9+9;
const int BASE1 = 499;
const int BASE2 = 131;

int n;
string s[MAXN];
int len[MAXN];
int p1[MAXN],p2[MAXN];

string ans;

unordered_set<int>st;

int change(char c){
    if('0'<=c && '9'>=c){
        return c-'0'+1;
    }
    return c-'A'+11;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        len[i]=s[i].length();
    }

    p1[0]=p2[0]=1;
    for(int i=1;i<MAXN;i++){
        p1[i]=p1[i-1]*BASE1%MOD1;
        p2[i]=p2[i-1]*BASE2%MOD2;
    }

    ans=s[1];
    for(int i=2;i<=n;i++){
        st.clear();
        int limit=min(len[i],(int)ans.length());
        int now1=0,now2=0;

        // 枚举后缀
        for(int j=ans.length()-1,k=1;k<=limit;j--,k++){
            now1=(change(ans[j])*p1[k-1]+now1)%MOD1;
            now2=(change(ans[j])*p2[k-1]+now2)%MOD2;
            st.insert(now1*MOD2+now2);
        }

        int res=-1;
        now1=now2=0;

        // 枚举前缀
        for(int j=0;j<limit;j++){
            now1=(now1*BASE1+change(s[i][j]))%MOD1;
            now2=(now2*BASE2+change(s[i][j]))%MOD2;
            if(st.find(now1*MOD2+now2)!=st.end()){
                res=j;
            }
        }

        for(int j=res+1;j<len[i];j++){
            ans+=s[i][j];
        }
    }
    cout<<ans<<endl;
    return 0;
}