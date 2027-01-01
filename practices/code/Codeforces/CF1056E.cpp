// https://codeforces.com/problemset/problem/1056/E
// 题意：给 01 串 s 和小写串 t。
// 将 s 中的 0 全部替换为同一个非空串 r0，
// 1 全部替换为另一个非空串 r1，r0 != r1。
// 求恰好得到 t 的不同有序替换方案数。
// 数据范围：2 <= len(s) <= 10^5，s 同时含 0 和 1。
// 1 <= len(t) <= 10^6。
// 难度评分：2100（CF 官方）
// 算法标签：字符串哈希、枚举
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e6+5;
const int MOD = 1e9+7;
const int BASE = 499;

int n,m;
string s;
int cnt0,cnt1;
int pos0,pos1;
string t;

int p[MAXN];
int h[MAXN];

void prepare(){
    p[0]=1;
    for(int i=1;i<=m;i++){
        p[i]=p[i-1]*BASE%MOD;
    }
    h[0]=t[0]-'a'+1;
    for(int i=1;i<m;i++){
        h[i]=(h[i-1]*BASE+t[i]-'a'+1)%MOD;
    }

    for(int i=n-1;i>=0;i--){
        if(s[i]=='0'){
            cnt0++;
            pos0=i;
        }
        else{
            cnt1++;
            pos1=i;
        }
    }
}

int gethash(int l,int r){
    int ans=h[r];
    if(l){
        ans=(ans-p[r-l+1]*h[l-1]%MOD+MOD)%MOD;
    }
    return ans;
}

signed main()
{
    cin>>s>>t;
    n=s.length();
    m=t.length();

    prepare();

    int ans=0;
    for(int i=1;i<=m/max(cnt0,cnt1);i++){
        int a,b;
        if(cnt0>cnt1){
            a=i;
            b=(m-cnt0*a)/cnt1;
            if(a*cnt0+b*cnt1!=m){
                continue;
            }
        }
        else{
            b=i;
            a=(m-cnt1*b)/cnt0;
            if(a*cnt0+b*cnt1!=m){
                continue;
            }
        }
        if(a<=0 || b<=0){
            continue;
        }
        int h0=0,h1=0;
        if(pos0<pos1){
            h0=gethash(0,a-1);
            h1=gethash(pos1*a,pos1*a+b-1);
            // for(int j=0;j<a;j++){
            //     h0=(h0*BASE+t[j]-'a'+1)%MOD;
            // }
            // for(int j=pos1*a;j<pos1*a+b;j++){
            //     h1=(h1*BASE+t[j]-'a'+1)%MOD;
            // }
        }
        else{
            h1=gethash(0,b-1);
            h0=gethash(pos0*b,pos0*b+a-1);
            // for(int j=0;j<b;j++){
            //     h1=(h1*BASE+t[j]-'a'+1)%MOD;
            // }
            // for(int j=pos0*b;j<pos0*b+a;j++){
            //     h0=(h0*BASE+t[j]-'a'+1)%MOD;
            // }            
        }

        if(h0==h1){
            continue;
        }

        int now=0;
        bool flag=true;
        for(int j=0;j<n;j++){
            if(s[j]=='0'){
                if(gethash(now,now+a-1)!=h0){
                    flag=false;
                    break;
                }
                now+=a;
            }
            else{
                if(gethash(now,now+b-1)!=h1){
                    flag=false;
                    break;
                }
                now+=b;
            }
        }

        if(flag){
            ans++;
        }
    }

    cout<<ans<<endl;
    return 0;
}
