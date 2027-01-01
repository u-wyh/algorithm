// https://codeforces.com/problemset/problem/963/D
// 题意：给主串 s 和 n 次查询 (k_i,m_i)。
// 每次求 s 的最短子串，使该子串中
// m_i 至少出现 k_i 次，无解输出 -1。
// 数据范围：1 <= len(s),n <= 10^5，
// 1 <= k_i <= len(s)。
// 模式串非空且互异，均为小写字母。
// 包括 s 在内的字符串总长 <= 10^5。
// 难度评分：2500（CF 官方）
// 算法标签：AC自动机、滑动窗口
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5;
const int MAXT = MAXN*500;

string s;
int n;
int k[MAXN];
string t[MAXN];

// struct node{
//     int pos,id;
// };
// node nums[MAXT];
// int nodecnt;

int cntt;
int trie[MAXN][26];
int fail[MAXN];
int last[MAXN];
int id[MAXN];
int ans[MAXN];

vector<int>vec[MAXN];

void insert(string s,int x){
    int len=s.length();
    int cur=0;
    for(int i=0;i<len;i++){
        int path=s[i]-'a';
        if(trie[cur][path]==0){
            trie[cur][path]=++cntt;
        }
        cur=trie[cur][path];
    }
    id[cur]=x;
}

void setfail(){
    queue<int>q;
    for(int i=0;i<26;i++){
        if(trie[0][i]){
            q.push(trie[0][i]);
        }
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        if(id[fail[u]]){
            last[u]=fail[u];
        }
        else{
            last[u]=last[fail[u]];
        }
        for(int i=0;i<26;i++){
            if(trie[u][i]==0){
                trie[u][i]=trie[fail[u]][i];
            }
            else{
                fail[trie[u][i]]=trie[fail[u]][i];
                q.push(trie[u][i]);
            }
        }
    }
}

// bool cmp(node a,node b){
//     if(a.id!=b.id){
//         return a.id<b.id;
//     }
//     else{
//         return a.pos<b.pos;
//     }
// }

int main()
{
    cin>>s;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>k[i]>>t[i];
        insert(t[i],i);
        ans[i]=-1;
    }
    setfail();

    int len=s.length();
    int cur=0;
    for(int i=0;i<len;i++){
        int path=s[i]-'a';
        cur=trie[cur][path];
        int now=cur;
        while(now){
            if(id[now]){
                // nums[++nodecnt]={i,id[now]};
                vec[id[now]].push_back(i);
            }
            now=last[now];
        }
    }

    // for(int i=1;i<=nodecnt;i++){
    //     vec[nums[i].id].push_back(nums[i].pos);
    // }
    for(int u=1;u<=n;u++){
        int leng=vec[u].size();
        if(leng<k[u]){
            ans[u]=-1;
        }
        else{
            ans[u]=len;
            for(int i=k[u]-1;i<leng;i++){
                ans[u]=min(ans[u],(int)t[u].length()+(vec[u][i]-vec[u][i+1-k[u]]));
            }
        }
    }
    // sort(nums+1,nums+nodecnt+1,cmp);

    // for(int i=1;i<=nodecnt;i++){
    //     cout<<nums[i].id<<":  "<<nums[i].pos<<endl;
    // }

    // for(int l=1;l<=nodecnt;){
    //     int r=l;
    //     while(r+1<=nodecnt && nums[r+1].id==nums[l].id){
    //         r++;
    //     }

    //     if(r-l+1<k[nums[l].id]){
    //         ans[nums[l].id]=-1;
    //     }
    //     else{
    //         int id=nums[l].id;
    //         ans[id]=len;
    //         int len=t[id].length();
    //         for(int i=l+k[id]-1;i<=r;i++){
    //             ans[id]=min(ans[id],len+(nums[i].pos-nums[i-k[id]+1].pos));
    //         }
    //     }

    //     // cout<<nums[l].id<<":  "<<l<<' '<<r<<"    ";
    //     // for(int i=l;i<=r;i++){
    //     //     cout<<nums[i].pos<<' ';
    //     // }
    //     // cout<<endl;

    //     l=r+1;
    // }

    for(int i=1;i<=n;i++){
        cout<<ans[i]<<endl;
    }

    return 0;
}
