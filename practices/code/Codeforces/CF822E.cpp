// https://codeforces.com/problemset/problem/822/E
// 题意：给两个小写字符串 s,t 和整数 x。
// 判断能否从 s 中选至多 x 个互不重叠的子串，
// 按它们在 s 中的顺序拼接得到 t。
// 输出 YES 或 NO。
// 数据范围：1 <= m <= n <= 10^5，1 <= x <= 30。
// s 长 n，t 长 m。
// 难度评分：2400（CF 官方）
// 算法标签：动态规划、字符串哈希、二分查找
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e5+5;
const int MAXX = 35;
const int MOD1 = 998244353;
const int BASE1 = 499;
const int MOD2 = 1e9+7;
const int BASE2 = 131;

int n,m,x;
string s,t;
int dp[MAXN][MAXX];

int p1[MAXN];
int hs1[MAXN];
int ht1[MAXN];
int p2[MAXN];
int hs2[MAXN];
int ht2[MAXN];

void prepare(){
    p1[0]=p2[0]=1;
    for(int i=1;i<=n;i++){
        p1[i]=(p1[i-1]*BASE1)%MOD1;
        p2[i]=(p2[i-1]*BASE2)%MOD2;
    }

    // hs1[0]=hs2[0]=s[0]-'a'+1;
    hs1[0]=hs2[0]=0;
    for(int i=1;i<=n;i++){
        hs1[i]=(hs1[i-1]*BASE1+s[i]-'a'+1)%MOD1;
        hs2[i]=(hs2[i-1]*BASE2+s[i]-'a'+1)%MOD2;
    }
    // ht1[0]=ht2[0]=t[0]-'a'+1;
    ht1[0]=ht2[0]=0;
    for(int i=1;i<=m;i++){
        ht1[i]=(ht1[i-1]*BASE1+t[i]-'a'+1)%MOD1;
        ht2[i]=(ht2[i-1]*BASE2+t[i]-'a'+1)%MOD2;
    }
}

int gethash(int l,int r,int *p,int *h,int MOD){
    int ans=h[r];
    ans=(ans-h[l-1]*p[r-l+1]%MOD+MOD)%MOD;
    return ans;
}

int lcp(int x,int y){
    int l=0,r=min(n-x+1,m-y+1),ans=0;
    while(l<=r){
        int mid=(l+r)>>1;
        if(gethash(x,x+mid-1,p1,hs1,MOD1)==gethash(y,y+mid-1,p1,ht1,MOD1)&&
           gethash(x,x+mid-1,p2,hs2,MOD2)==gethash(y,y+mid-1,p2,ht2,MOD2)){
            ans=mid;
            l=mid+1;
        }
        else{
            r=mid-1;
        }
    }
    return ans;
}

signed main()
{
    cin>>n>>s>>m>>t>>x;
    s=" "+s;
    t=" "+t;
    prepare();

    for(int i=0;i<=n;i++){
        for(int k=0;k<=x;k++){
            int j=dp[i][k];

            // 已经完成匹配
            if(j==m){
                cout<<"YES"<<endl;
                return 0;
            }
            
            if(i==n){
                continue;
            }

            dp[i+1][k]=max(dp[i+1][k],j);
            
            if(k==x || s[i+1]!=t[j+1]){
                continue;
            }

            int len=lcp(i+1,j+1);
            dp[i+len][k+1]=max(dp[i+len][k+1],j+len);
        }
    }

    if(dp[n][x]==m){
        cout<<"YES"<<endl;
    }
    else{
        cout<<"NO"<<endl;
    }
    return 0;
}
