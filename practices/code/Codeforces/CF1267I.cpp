// https://codeforces.com/problemset/problem/1267/I
// 题意：给 2n 名实力互异的选手，可询问两人谁更强。
// 比较结果要能唯一确定最强的 n 人，
// 且这 n 人的实力顺序仍至少有两种可能。
// 完成比较后输出 !。
// 数据范围：3 <= n <= 100，多测 T >= 1。
// 所有测试的 n^2 之和 <= 10^4。
// 每组最多 4n^2 次比较。
// 难度评分：2600（CF 官方）
// 算法标签：交互题、贪心
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 205;

int n;
int cmp[MAXN][MAXN];

int nums1[MAXN];
int cnt1;
int nums2[MAXN];
int cnt2;

int ask(int x,int y){
    cout<<"? "<<x<<' '<<y<<endl;
    char c;
    cin>>c;
    return c=='>'?1:-1;
}

int calc(int *nums,int cnt){
    for(int i=1;i<=cnt;i++){
        int x=nums[i];
        bool flag=true;
        for(int j=1;j<=cnt;j++){
            if(i!=j){
                int y=nums[j];
                if(cmp[x][y]==0){
                    int res=ask(x,y);
                    cmp[x][y]=res;
                    cmp[y][x]=-res;
                }
                if(cmp[x][y]==1){
                    flag=false;
                    break;
                }
            }
        }
        if(flag){
            return x;
        }
    }
}

void solve(){
    cin>>n;
    for(int i=1;i<=2*n;i++){
        for(int j=1;j<=2*n;j++){
            cmp[i][j]=0;
        }
    }
    
    cnt1=0,cnt2=0;
    for(int i=1;i<=(n+1)/2;i++){
        nums1[++cnt1]=i;
    }
    for(int i=(n+1)/2+1;i<=n+1;i++){
        nums2[++cnt2]=i;
    }

    for(int i=n+2;i<=2*n;i++){
        int a=calc(nums1,cnt1);
        int b=calc(nums2,cnt2);
        int res=ask(a,b);
        if(res==1){
            for(int j=1;j<=cnt2;j++){
                if(nums2[j]==b){
                    nums2[j]=i;
                }
            }
        }
        else{
            for(int j=1;j<=cnt1;j++){
                if(nums1[j]==a){
                    nums1[j]=i;
                }
            }
        }
    }
    int a=calc(nums1,cnt1);
    int b=calc(nums2,cnt2);
    ask(a,b);
    cout<<"!"<<endl;
}

int main()
{
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
