// https://codeforces.com/problemset/problem/1451/E2
// 题意：隐藏 n 个整数，可询问两个不同位置的
// 按位与 AND、按位或 OR、异或 XOR。
// 在查询限制内还原整个数组。
// 数据范围：4 <= n <= 2^16，n 为 2 的幂。
// 0 <= a_i < n，最多 n+1 次查询。
// 难度评分：2300（CF 官方）
// 算法标签：交互题、位运算
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1<<17;

int n;
int val[MAXN];
int pos[MAXN];
int a,b;

int ask(string s,int i,int j){
    cout<<s<<' '<<i<<' '<<j<<endl;
    int res;
    cin>>res;
    return res;
}

int main()
{
    cin>>n;
    pos[0]=1;
    for(int i=2;i<=n;i++){
        val[i]=ask("XOR",1,i);
        if(pos[val[i]]){
            a=pos[val[i]];
            b=i;
        }
        pos[val[i]]=i;
    }
    if(a){
        int res=ask("AND",a,b);
        if(a==1 || b==1){

        }
        else{
            res=res^val[a];
        }
        for(int i=1;i<=n;i++){
            val[i]=res^val[i];
        }
    }
    else{
        int res1=ask("AND",1,pos[1]);
        int res2=ask("AND",1,pos[2]);
        int res=res1|res2;
        for(int i=1;i<=n;i++){
            val[i]=res^val[i];
        }
    }

    cout<<"! ";
    for(int i=1;i<=n;i++){
        cout<<val[i]<<' ';
    }
    cout<<endl;
    return 0;
}
