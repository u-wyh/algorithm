// https://codeforces.com/problemset/problem/1451/E2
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
