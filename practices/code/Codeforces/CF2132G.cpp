// https://codeforces.com/problemset/problem/2132/G
// 题意：给 n 行 m 列的小写字母矩阵。
// 只能在原矩阵外补格子，扩成更大的矩形，
// 要求旋转 180 度后与自身相同，
// 且至少一个原格子旋转后仍落在原区域。
// 求最少补多少格。
// 数据范围：1 <= T <= 10^5，1 <= n,m <= 10^6。
// 每组 n*m <= 10^6，多测 n*m 总和 <= 10^6。
// 难度评分：2600（CF 官方）
// 算法标签：二维字符串哈希、枚举
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e6+5;
const int MAXM = 2e6+5;
const int MOD1 = 998244353;
const int MOD2 = 1e9+7;
const int INF = 1e18;

int n,m;
int a[MAXM];
int b[MAXM];

int id(int x,int y){
    return x*(m+1)+y;
}

struct Hash{
    int X,Y,MOD;
    int px[MAXN];
    int py[MAXN];
    int h[MAXM];

    void prepare(int x,int y,int mod){
        X=x,Y=y,MOD=mod;

        px[0]=py[0]=1;
        for(int i=1;i<=n;i++){
            px[i]=px[i-1]*X%MOD;
        }
        for(int i=1;i<=m;i++){
            py[i]=py[i-1]*Y%MOD;
        }
    }

    void build(int *a){
        for(int i=0;i<=n;i++){
            h[id(i,0)]=0;
        }
        for(int j=0;j<=m;j++){
            h[id(0,j)]=0;
        }

        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                int cur=id(i,j);
                h[cur]=(h[id(i-1,j)]*X%MOD 
                        +h[id(i,j-1)]*Y%MOD
                        -h[id(i-1,j-1)]*X%MOD*Y%MOD
                        +a[cur]+MOD)%MOD;
                
            }
        }
    }

    int gethash(int x1,int y1,int x2,int y2){
        int dx=x2-x1+1;
        int dy=y2-y1+1;
        int ans=h[id(x2,y2)];

        ans=(ans-h[id(x1-1,y2)]*px[dx]%MOD+MOD)%MOD;
        ans=(ans-h[id(x2,y1-1)]*py[dy]%MOD+MOD)%MOD;
        ans=(ans+h[id(x1-1,y1-1)]*px[dx]%MOD*py[dy]%MOD)%MOD;

        return ans;
    }
};

Hash A1,A2;
Hash B1,B2;

void prepare(){
    A1.prepare(499,131,MOD1);
    B1.prepare(499,131,MOD1);

    A2.prepare(233,10007,MOD2);
    B2.prepare(233,10007,MOD2);

    A1.build(a);
    A2.build(a);
    B1.build(b);
    B2.build(b);
}

bool check(int dx,int dy){
    int x1=max(1ll,1+dx);
    int y1=max(1ll,1+dy);
    int x2=min(n,n+dx);
    int y2=min(m,m+dy);

    if(A1.gethash(x1,y1,x2,y2)!=
       B1.gethash(x1-dx,y1-dy,x2-dx,y2-dy)){
        return false;
    }

    if(A2.gethash(x1,y1,x2,y2)!=
       B2.gethash(x1-dx,y1-dy,x2-dx,y2-dy)){
        return false;
    }

    return true;
}

void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        string s;
        cin>>s;
        for(int j=1;j<=m;j++){
            a[id(i,j)]=s[j-1]-'a'+1;
            b[id(n-i+1,m-j+1)]=s[j-1]-'a'+1;
        }
    }

    prepare();

    int ans=INF;

    for(int dx=1-n;dx<n;dx++){
        for(int dy=1-m;dy<m;dy++){
            int cost=(n+abs(dx))*(m+abs(dy))-n*m;

            // 最优性剪枝
            if(cost>=ans){
                continue;
            }

            if(check(dx,dy)){
                ans=cost;
            }
        }
    }

    cout<<ans<<"\n";
}

signed main()
{
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
