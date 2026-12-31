// https://codeforces.com/problemset/problem/825/F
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