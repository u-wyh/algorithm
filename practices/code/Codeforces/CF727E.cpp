// https://codeforces.com/problemset/problem/727/E
// 题意：给 n 个游戏名称顺序拼成的环形字符串，
// 每个名称长度 k，另给 g 个互异的候选名称。
// 选择一个环上起点，按长度 k 划分 n 段，
// 要求每段是候选名且不重复。
// 输出 YES 与名称编号序列，无解输出 NO。
// 数据范围：1 <= n,k <= 10^5，n*k <= 10^6。
// n <= g <= 10^5，g*k <= 2*10^6。
// 所有字符为小写字母。
// 难度评分：2300（CF 官方）
// 算法标签：字符串哈希、枚举
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD1 = 998244353;
const int BASE1 = 499;
const int MOD2 = 1e9+7;
const int BASE2 = 131; 
const int MAXN = 1e6+5;
const int MAXM = 1e5+5;

int n,k,g;
string s;
string t[MAXM];
int vis[MAXN];

int p1[MAXN];
int p2[MAXN];
int h1[MAXN<<1];
int h2[MAXN<<1];

unordered_map<int,int>mp;

int cnt;
int ans[MAXN];

void prepare(){
    s=s+s;

    p1[0]=p2[0]=1;
    for(int i=1;i<=k;i++){
        p1[i]=p1[i-1]*BASE1%MOD1;
        p2[i]=p2[i-1]*BASE2%MOD2;
    }

    h1[0]=h2[0]=s[0]-'a'+1;
    for(int i=1;i<2*n*k;i++){
        h1[i]=(h1[i-1]*BASE1+s[i]-'a'+1)%MOD1;
        h2[i]=(h2[i-1]*BASE2+s[i]-'a'+1)%MOD2;
    }

    for(int i=1;i<=g;i++){
        int now1=0,now2=0;
        for(int j=0;j<k;j++){
            now1=(now1*BASE1+t[i][j]-'a'+1)%MOD1;
            now2=(now2*BASE2+t[i][j]-'a'+1)%MOD2;
        }
        int val=now1*MOD2+now2;
        mp[val]=i;
    }
}

int gethash(int l,int r,int *h,int *p,int MOD){
    int ans=h[r];
    if(l){
        ans=(ans-(h[l-1]*p[r-l+1])%MOD+MOD)%MOD;
    }
    return ans;
}

signed main()
{
    cin>>n>>k>>s;
    cin>>g;
    for(int i=1;i<=g;i++){
        cin>>t[i];
    }

    prepare();

    int all=n*k;

    for(int i=1;i<=k;i++){
        cnt=0;
        for(int l=i-1;l<all+i-1;l+=k){
            int r=l+k-1;
            int now1=gethash(l,r,h1,p1,MOD1);
            int now2=gethash(l,r,h2,p2,MOD2);
            int val=now1*MOD2+now2;
            if(mp.count(val)==0){
                break;
            }
            int id=mp[val];
            if(vis[id]==i){
                break;
            }
            vis[id]=i;
            ans[++cnt]=id;
        }
        if(cnt==n){
            cout<<"YES"<<endl;
            for(int i=1;i<=n;i++){
                cout<<ans[i]<<' ';
            }
            cout<<endl;
            return 0;
        }
    }
    cout<<"NO"<<endl;
    return 0;
}
