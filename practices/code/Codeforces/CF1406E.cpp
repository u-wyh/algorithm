// https://codeforces.com/problemset/problem/1406/E
// 题意：在 1 到 n 中隐藏一个整数 x。
// A a 统计集合中 a 的倍数个数；
// B a 统计并删除这些倍数，但 x 永不删除。
// C a 提交猜测，求 x。
// 数据范围：1 <= n <= 10^5。
// A、C 参数在 [1,n]，B 参数在 [2,n]。
// 最多进行 10000 次操作。
// 难度评分：2600（CF 官方）
// 算法标签：交互题、线性筛、分块
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5;
const int MAXB = 100;

int n;
int prime[MAXN];
int cnt;
bool vis[MAXN];

void prepare(int n){
    for(int i=2;i<=n;i++){
        if(!vis[i]){
            prime[++cnt]=i;
        }
        for(int j=1;j<=cnt&& i*prime[j]<=n ;j++){
            vis[i*prime[j]]=true;
            if(i%prime[j]==0){
                break;
            }
        }
    }
}

int askA(int x){
    cout<<"A "<<x<<endl;
    int res;
    cin>>res;
    return res;
}

int askB(int x){
    cout<<"B "<<x<<endl;
    int res;
    cin>>res;
    return res;
}

void answer(int x){
    cout<<"C "<<x<<endl;
}

int main()
{
    cin>>n;
    prepare(n);

    int ans=1;
    int pos=0;
    for(int i=1;i<=cnt;i++){
        if(prime[i]*prime[i]>n){
            break;
        }
        pos=i;
        askB(prime[i]);
        int now=prime[i];
        while(now<=n && askA(now)){
            ans*=prime[i];
            now*=prime[i];
        }
    }

    if(ans>1){
        for(int i=pos+1;i<=cnt;i++){
            int p=prime[i];
            if(askB(p)==2){
                answer(ans*p);
                return 0;
            }
        }
        answer(ans);
    }
    else{
        for(int l=pos+1;l<=cnt;l+=MAXB){
            int r=min(cnt,l+MAXB-1);
            for(int i=l;i<=r;i++){
                askB(prime[i]);
            }

            if(askA(1)!=cnt-r+1){
                for(int i=l;i<=r;i++){
                    if(askA(prime[i])){
                        answer(prime[i]);
                        return 0;
                    }
                }
            }
        }
        answer(1);
    }
    return 0;
}
