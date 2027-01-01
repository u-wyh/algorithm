// https://codeforces.com/problemset/problem/1137/B
// 题意：给两个 01 串 s,t，可任意重排 s 的字符。
// 构造一个重排，使 t 作为连续子串的
// 出现次数最大，输出任意最优的重排。
// 数据范围：1 <= len(s),len(t) <= 5*10^5。
// 难度评分：1600（CF 官方）
// 算法标签：KMP、贪心
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e5+5;

int n,m;
string s,t;
int nxt[MAXN];

void calcnext(string s){
    int n=s.length()-1;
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
    cin>>s>>t;
    n=s.length();
    m=t.length();
    string ans=t;
    s=" "+s;
    t=" "+t;

    int cnts0=0,cnts1=0;
    int cntt0=0,cntt1=0;
    for(int i=1;i<=n;i++){
        if(s[i]=='0'){
            cnts0++;
        }
        else{
            cnts1++;
        }
    }
    for(int i=1;i<=m;i++){
        if(t[i]=='0'){
            cntt0++;
        }
        else{
            cntt1++;
        }
    }

    if(cnts0<cntt0 || cnts1<cntt1){
        cout << s.substr(1) << endl;
    }
    else{
        calcnext(t);
        int boarder=nxt[m];
        int need0=cntt0,need1=cntt1;
        for(int i=1;i<=boarder;i++){
            if(t[i]=='0'){
                need0--;
            }
            else{
                need1--;
            }
        }

        cnts0-=cntt0,cnts1-=cntt1;
        while(cnts0>=need0 && cnts1>=need1){
            cnts0-=need0;
            cnts1-=need1;

            for(int i=boarder+1;i<=m;i++){
                ans+=t[i];
            }
        }
        while(cnts0--){
            ans+='0';
        }
        while(cnts1--){
            ans+='1';
        }
        cout<<ans<<endl;
    }
    return 0;
}
