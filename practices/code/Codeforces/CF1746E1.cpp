// https://codeforces.com/problemset/problem/1746/E1
// 题意：隐藏整数 x，可以询问 x 是否属于某个非空集合。
// 相邻两次询问至少有一次回答真实。
// x 可变化，但始终要与已有回答相容。
// 最多两次猜测机会，猜测结果真实，求 x。
// 数据范围：1 <= x <= n <= 10^5。
// 最多 82 次集合询问，最多 2 次猜测。
// 难度评分：2500（CF 官方）
// 算法标签：交互题、构造
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5;

int n;
int ans[MAXN];
int cnt;

int a[MAXN];
int acnt;
int b[MAXN];
int bcnt;
int c[MAXN];
int ccnt;
int d[MAXN];
int dcnt;

string ask1(){
    cout<<"? "<<(acnt+bcnt)<<' ';
    for(int i=1;i<=acnt;i++){
        cout<<a[i]<<' ';
    }
    for(int i=1;i<=bcnt;i++){
        cout<<b[i]<<' ';
    }
    cout<<endl;
    string res;
    cin>>res;
    return res;
}

string ask2(){
    cout<<"? "<<(acnt+ccnt)<<' ';
    for(int i=1;i<=acnt;i++){
        cout<<a[i]<<' ';
    }
    for(int i=1;i<=ccnt;i++){
        cout<<c[i]<<' ';
    }
    cout<<endl;
    string res;
    cin>>res;
    return res;
}

void calc(int s){
    cnt=0;
    if(s>=8){
        s-=8;
        for(int i=1;i<=dcnt;i++){
            ans[++cnt]=d[i];
        }
    }
    if(s>=4){
        s-=4;
        for(int i=1;i<=ccnt;i++){
            ans[++cnt]=c[i];
        }
    }
    if(s>=2){
        s-=2;
        for(int i=1;i<=bcnt;i++){
            ans[++cnt]=b[i];
        }
    }
    if(s>=1){
        s-=1;
        for(int i=1;i<=acnt;i++){
            ans[++cnt]=a[i];
        }
    }
}

string ask(int x){
    cout<<"? 1 "<<x<<endl;
    string res;
    cin>>res;
    return res;
}

void guess(int x){
    cout<<"! "<<x<<endl;
    string res;
    cin>>res;
    if(res==":)"){
        exit(0);
    }
}

void finish(){
    if(cnt<=2){
        for(int i=1;i<=cnt;i++){
            guess(ans[i]);
        }
        return;
    }

    int x=ans[1];
    int y=ans[2];
    int z=ans[3];

    if(ask(x)=="YES" || ask(x)=="YES"){
        guess(x);

        // 猜错说明上一次YES是假话
        // 因此下一次询问一定是真话
        if(ask(y)=="YES"){
            guess(y);
        }
        else{
            guess(z);
        }
    }
    else{
        // 连续两次NO，排除x
        guess(y);
        guess(z);
    }
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        ans[i]=i;
    }
    cnt=n;

    for(int i=1;i<=41;i++){
        acnt=bcnt=ccnt=dcnt=0;
        for(int j=1;j<=cnt;j++){
            if(j%4==1){
                a[++acnt]=ans[j];
            }
            else if(j%4==2){
                b[++bcnt]=ans[j];
            }
            else if(j%4==3){
                c[++ccnt]=ans[j];
            }
            else{
                d[++dcnt]=ans[j];
            }
        }
        string s1=ask1();
        string s2=ask2();

        if(s1=="YES" && s2=="YES"){
            calc(7);
        }
        else if(s1=="YES" && s2=="NO"){
            calc(11);
        }
        else if(s1=="NO" && s2=="YES"){
            calc(13);
        }
        else{
            calc(14);
        }

        if(cnt<=3){
            break;
        }
    }

    finish();
}

int main()
{
    solve();
    return 0;
}
