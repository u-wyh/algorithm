// https://codeforces.com/problemset/problem/1765/G
// 题意：隐藏长度 n 且首字符为 0 的二进制串。
// 可查任一前缀的最长相同真前后缀长度，
// 或最长逐位相反的真前后缀长度。
// 在询问限制内还原字符串。
// 数据范围：1 <= T <= 100，2 <= n <= 1000。
// 每组最多 789 次查询。
// 难度评分：2600（CF 官方）
// 算法标签：交互题、随机化
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3+5;

mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());

int n;
int s[MAXN];
int fa[MAXN];
int rev[MAXN];

int ask(int op,int i){
    cout<<op<<' '<<i<<endl;
    int res;
    cin>>res;
    return res;
}

void solve(){
    cin>>n;

    s[1]=0;
    s[2]=ask(1,2)^1;

    int i=n;
    while(i>2){
        int op=rnd()%2;
        int res=ask(op+1,i);

        if(res>=2){
            for(int j=1;j<=res;j++){
                fa[i-res+j]=j;
                rev[i-res+j]=op;
            }
            i-=res;
        }
        else{
            fa[i]=1;
            rev[i]=res^op^1;

            if(res==s[2]){
                i--;
            }
            else{
                fa[i-1]=1;
                rev[i-1]=op^1;
                i-=2;
            }
        }
    }

    for(int i=3;i<=n;i++){
        s[i]=s[fa[i]]^rev[i];
    }

    cout<<0<<' ';
    for(int i=1;i<=n;i++){
        cout<<s[i];
    }
    cout<<endl;

    int res;
    cin>>res;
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
