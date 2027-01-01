// https://codeforces.com/problemset/problem/1029/A
// 题意：给长度 n 的小写串 t 和整数 k。
// 构造最短字符串，使 t 恰好出现 k 次。
// 匹配可以重叠，题目保证答案唯一。
// 数据范围：1 <= n,k <= 50。
// 难度评分：1300（CF 官方）
// 算法标签：KMP、构造
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 55;

int n,k;
string s;
string ans;
int nxt[MAXN];

void calcnext(){
    nxt[1]=0;
    for(int i=2,j=0;i<=n;i++){
        while(j>0 && s[i]!=s[j+1]){
            j=nxt[j];
        }
        if(s[i]==s[j+1]){
            j++;
        }
        nxt[i]=j;
    }
}

int main()
{
    cin>>n>>k>>s;
    s=" "+s;
    calcnext();

    ans=s;
    for(int i=2;i<=k;i++){
        int st=nxt[n];
        for(int j=st+1;j<=n;j++){
            ans+=s[j];
        }
    }
    cout<<ans<<endl;
    return 0;
}
