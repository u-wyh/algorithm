// https://codeforces.com/problemset/problem/271/D
// 题意：给小写串 s、26 个字母的好坏标记和 k。
// 最多含 k 个坏字母的子串是好子串。
// 求不同好子串的数量，相同内容只计一次。
// 数据范围：1 <= len(s) <= 1500，
// 0 <= k <= len(s)。
// 标记长度为 26，仅含 0 和 1。
// 难度评分：1800（CF 官方）
// 算法标签：字典树、枚举
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1505;
const int MAXM = MAXN*MAXN/2;

int nodecnt;
int trie[MAXM][26];
string s;
int val[MAXN];
int limit;

int main()
{
    cin>>s;
    for(int i=0;i<26;i++){
        char c;
        cin>>c;
        val[i]=c-'0';
        val[i]=1-val[i];
    }

    cin>>limit;
    int n=s.length();
    for(int l=0;l<n;l++){
        int now=0;
        int cur=0;
        for(int r=l;r<n;r++){
            int path=s[r]-'a';
            now+=val[path];
            if(now>limit){
                break;
            }

            if(trie[cur][path]==0){
                trie[cur][path]=++nodecnt;
            }
            cur=trie[cur][path];
        }
    }
    cout<<nodecnt<<endl;
    return 0;
}
