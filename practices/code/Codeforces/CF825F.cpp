// https://codeforces.com/problemset/problem/825/F
// 题意：给小写字符串 s，将它分割成若干连续段。
// 每段表示为十进制正整数 a 和非空串 p，
// 表示 p 重复 a 次，a 无前导零。
// 压缩长度为各段数字位数与 p 长度之和，求最小值。
// 数据范围：1 <= len(s) <= 8000。
// 难度评分：2400（CF 官方）
// 算法标签：KMP、动态规划
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 8e3+5;
const int INF = 1e9;

int n;
string s;

int nxt[MAXN];
int dp[MAXN];
int digits[MAXN];

int main()
{
    cin>>s;
    n=s.length();
    s=" "+s;
    
    for(int i=1;i<=n;i++){
        digits[i]=digits[i/10]+1;
        dp[i]=INF;
    }
    dp[0]=0;

    for(int l=1;l<=n;l++){
        nxt[1]=0;
        dp[l]=min(dp[l-1]+2,dp[l]);
        for(int r=l+1,j=0;r<=n;r++){
            while(j && s[r]!=s[j+l]){
                j=nxt[j];
            }
            if(s[r]==s[j+l]){
                j++;
            }
            int len=r-l+1;
            nxt[len]=j;
            int p=len-nxt[len];
            if(len%p!=0){
                p=len;
            }
            dp[r]=min(dp[r],dp[l-1]+p+digits[len/p]);
        }
    }
    cout<<dp[n]<<endl;
    return 0;
}