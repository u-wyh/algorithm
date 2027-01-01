// https://codeforces.com/problemset/problem/2129/C3
// 题意：隐藏一个同时含左右括号的长度 n 的串。
// 询问若干可重复编号拼成的串中，
// 非空合法括号子串的个数。
// 还原原括号串。
// 数据范围：1 <= T <= 20，2 <= n <= 1000。
// 每次选择 1 到 1000 个编号，最多 100 次。
// 难度评分：2300（CF 官方）
// 算法标签：交互题、二分查找、构造
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3+5;

int n;
int val[]={0,1,2,3,5,7,10,15,21,30,43,61,87,123};
int cost[14];
int ans[MAXN];

int nums[14];
int cnt;

int ask(int x){
    cout<<"? ";
    int all=0;
    for(int i=1;i<=cnt;i++){
        all+=2*val[i];
    }
    all+=cnt;
    cout<<all;
    for(int i=1;i<=cnt;i++){
        for(int j=1;j<=val[i];j++){
            cout<<' '<<nums[i]<<' '<<x;
        }
        cout<<' '<<x;
    }
    cout<<endl;
    int res;
    cin>>res;
    return res;
}

void solve(){
    cin>>n;

    cout<<"? "<<n;
    for(int i=1;i<=n;i++){
        cout<<' '<<i;
    }
    cout<<endl;

    int res;
    cin>>res;
    if(res==0){
        int l=1,r=n-1,pos=r;
        while(l<=r){
            int mid=(l+r)>>1;
            cout<<"? 2 "<<n<<' '<<mid<<endl;
            int res;
            cin>>res;
            if(res>0){
                pos=mid;
                l=mid+1;
            }
            else{
                r=mid-1;
            }
        }

        cout<<"! ";
        for(int i=1;i<=pos;i++){
            cout<<')';
        }
        for(int i=pos+1;i<=n;i++){
            cout<<'(';
        }
        cout<<endl;
    }
    else{
        int l=2,r=n,pos=n;
        while(l<=r){
            int mid=(l+r)>>1;

            cout<<"? "<<mid;
            for(int i=1;i<=mid;i++){
                cout<<' '<<i;
            }
            cout<<endl;

            cin>>res;
            if(res>0){
                pos=mid;
                r=mid-1;
            }
            else{
                l=mid+1;
            }
        }

        for(int i=1;i<=n;i+=13){
            int j=min(n,i+12);
            cnt=(j-i+1);
            for(int k=1;k<=cnt;k++){
                nums[k]=i+k-1;
            }
            int res=ask(pos);
            for(int k=cnt;k>=1;k--){
                ans[nums[k]]=res/cost[k];
                res%=cost[k];
            }
        }

        cout<<"! ";
        for(int i=1;i<=n;i++){
            if(ans[i]==0){
                cout<<')';
            }
            else{
                cout<<"(";
            }
        }
        cout<<endl;
    }
}

int main()
{
    for(int i=1;i<=13;i++){
        cost[i]=val[i]*(val[i]+1)/2;
    }
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
