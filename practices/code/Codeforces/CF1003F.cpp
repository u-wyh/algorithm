// https://codeforces.com/problemset/problem/1003/F
// 题意：给 n 个单词组成的文本，单词间有一个空格。
// 最多选一种连续单词片段的缩写，
// 将至少两处相同且不重叠的片段替换为
// 各单词首字母组成的串。求最短文本长度。
// 数据范围：1 <= n <= 300，文本长度 <= 10^5。
// 单词非空，均由小写字母组成。
// 难度评分：2200（CF 官方）
// 算法标签：字符串哈希、枚举、贪心
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 305;
const int MOD = 1e9+7;
const int BASE = 499;

int n,all;
string s[MAXN];
int a[MAXN];
int sum[MAXN];

map<string,int>mp;
int cntt;

int p[MAXN];
int h[MAXN];

void prepare(){
    p[0]=1;
    for(int i=1;i<=n;i++){
        p[i]=p[i-1]*BASE%MOD;
        h[i]=(h[i-1]*BASE+a[i])%MOD;
    }
}

int gethash(int l,int r){
    return (h[r]-h[l-1]*p[r-l+1]%MOD+MOD)%MOD;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];

        // 将相同的单词映射为相同的编号
        if(!mp.count(s[i])){
            mp[s[i]]=++cntt;
        }
        a[i]=mp[s[i]];

        // 只统计字母数量，不包含空格
        sum[i]=sum[i-1]+s[i].length();
    }

    prepare();

    // 原始文本长度
    all=sum[n]+n-1;
    int ans=all;

    // 枚举缩写片段
    for(int l=1;l<=n;l++){
        for(int r=l;r<=n;r++){
            int len=r-l+1;

            // 至少需要两个互不重叠的片段
            if(len*2>n){
                break;
            }

            int val=gethash(l,r);
            int cnt=0;

            // 贪心选择尽可能多的互不重叠的片段
            for(int i=1;i+len-1<=n;){
                if(gethash(i,i+len-1)==val){
                    cnt++;
                    i+=len;
                }
                else{
                    i++;
                }
            }

            if(cnt>=2){
                int cost=sum[r]-sum[l-1]-1;
                ans=min(ans,all-cnt*cost);
            }
        }
    }

    cout<<ans<<endl;
    return 0;
}