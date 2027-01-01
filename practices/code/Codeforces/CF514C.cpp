// https://codeforces.com/problemset/problem/514/C
// 题意：给字典中 n 个串和 m 个查询串。
// 每次判断字典内是否存在与查询串等长
// 且恰好一个位置不同的串。输出 YES 或 NO。
// 数据范围：0 <= n,m <= 3*10^5。
// 所有字符串非空，字符仅为 a,b,c。
// 所有字符串总长度 <= 6*10^5。
// 难度评分：2000（CF 官方）
// 算法标签：字符串哈希、枚举
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 3e5+5;
const int MAXM = 6e5+5;
const int MOD1 = 998244353;
const int BASE1 = 499;
const int MOD2 = 1e9+7;
const int BASE2 = 131;

int n,m;
unordered_set<int>st;

int p1[MAXM];
int p2[MAXM];

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;
    for(int i=1;i<=n;i++){
        string s;
        cin>>s;
        int len=s.length();
        int now1=0,now2=0;
        for(int j=0;j<len;j++){
            now1=(now1*BASE1+s[j]-'a'+1)%MOD1;
            now2=(now2*BASE2+s[j]-'a'+1)%MOD2;
        }
        int val=now1*MOD2+now2;
        st.insert(val);
    }

    p1[0]=p2[0]=1;
    for(int i=1;i<MAXM;i++){
        p1[i]=p1[i-1]*BASE1%MOD1;
        p2[i]=p2[i-1]*BASE2%MOD2;
    }

    for(int i=1;i<=m;i++){
        string s;
        cin>>s;
        int len=s.length();
        int now1=0,now2=0;
        bool flag=false;

        for(int j=0;j<len;j++){
            now1=(now1*BASE1+s[j]-'a'+1)%MOD1;
            now2=(now2*BASE2+s[j]-'a'+1)%MOD2;
        }

        // 枚举修改的位置
        for(int j=0;j<len;j++){
            // 枚举修改后的字符
            for(char c='a';c<='c';c++){
                if(c==s[j]){
                    continue;
                }

                int diff=c-s[j];
                int tmp1=(now1+diff*p1[len-j-1]+2*MOD1)%MOD1;
                int tmp2=(now2+diff*p2[len-j-1]+2*MOD2)%MOD2;
                int val=tmp1*MOD2+tmp2;

                if(st.count(val)){
                    flag=true;
                    break;
                }
            }
            if(flag){
                break;
            }
        }

        if(flag){
            cout<<"YES\n";
        }
        else{
            cout<<"NO\n";
        }
    }

    return 0;
}