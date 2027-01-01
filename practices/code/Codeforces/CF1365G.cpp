// https://codeforces.com/problemset/problem/1365/G
// 题意：隐藏长度 n 的非负整数数组 a。
// 每次查询非空下标集合，返回集合元素按位或。
// 至多 13 次查询，求每个 i 除去 a_i 后
// 其他所有元素的按位或。
// 数据范围：2 <= n <= 1000，0 <= a_i <= 2^63-1。
// 查询下标互异，均在 [1,n] 内。
// 难度评分：2800（CF 官方）
// 算法标签：交互题、位运算、构造
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 2000;

int n;
int cnt;
int id[MAXN];

int ans[13];

int onecnt(int x){
    int ans=0;
    while(x){
        if(x&1){
            ans++;
        }
        x>>=1;
    }
    return ans;
}

int ask(int i){
    int cnt=0;
    for(int x=1;x<=n;x++){
        if(id[x]&(1<<i)){
            cnt++;
        }
    }
    if(cnt==0){
        return 0;
    }

    cout<<"? "<<cnt;
    for(int x=1;x<=n;x++){
        if(id[x]&(1<<i)){
            cout<<' '<<x;
        }
    }
    cout<<endl;

    int res;
    cin>>res;
    return res;
}

signed main()
{
    cin>>n;

    for(int i=0;i<(1<<13);i++){
        int one=onecnt(i);
        if(one==6){
            id[++cnt]=i;
        }
        if(cnt==n){
            break;
        }
    }

    for(int i=0;i<13;i++){
        ans[i]=ask(i);
    }

    cout<<"!";
    for(int x=1;x<=n;x++){
        int res=0;
        for(int i=0;i<13;i++){
            if((id[x]&(1<<i))==0){
                res|=ans[i];
            }
        }
        cout<<' '<<res;
    }
    cout<<endl;
    return 0;
}
