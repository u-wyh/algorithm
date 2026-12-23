// https://codeforces.com/problemset/problem/1773/H
#include<bits/stdc++.h>
using namespace std;

string same;
string closer;

string ask(int x,int y){
    cout<<x<<' '<<y<<endl;
    string s;
    getline(cin,s);
    if(s.back()=='!'){
        exit(0);
    }
    return s;
}

string query(int op,int x){
    if(op==0){
        return ask(x,0);
    }
    else{
        return ask(0,x);
    }
}

int calc(int op){
    int l=0,r=1000000;
    while(l<r){
        int mid=(l+r)>>1;
        query(op,mid+1);
        string s=query(op,mid);

        if(s==closer){
            r=mid;
        }
        else{
            l=mid+1;
        }

        if(l==r){
            break;
        }

        if(s==closer){
            s=query(op,l);
            int sum=l+mid;
            if(s==same){
                return sum/2;
            }
            else if(s==closer){
                r=(sum-1)/2;
            }
            else{
                l=sum/2+1;
            }
        }
        else{
            s=query(op,r);
            int sum=(mid+r);

            if(s==same){
                return sum/2;
            }
            else if(s==closer){
                l=sum/2+1;
            }
            else{
                r=(sum-1)/2;
            }
        }
    }
    return l;
}

int main()
{
    ask(0,0);
    same=ask(0,0);
    closer=ask(1,1);

    if(same==closer){
        ask(0,1);
        ask(1,0);
    }
    else{
        int x=calc(0);
        int y=calc(1);
        ask(x,y);
    }
    return 0;
}