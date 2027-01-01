// https://www.luogu.com.cn/problem/P10196
// 题意：每分钟可制作 a 个用例，花费 3^(a-1)，
// a=0 时花费 0；依次加入 D 个要求。
// 第 i 个要求是前 m_i 分钟至少制作 b_i 个。
// 每次输出满足当前全部要求的最小花费模 10^9+7。
// 数据范围：1 <= D <= 2*10^5，1 <= m_i <= 10^6。
// 1 <= b_i <= 10^12。
// 难度评分：2900（估算）
// 算法标签：凸包、平衡树、快速幂
#include<bits/stdc++.h>
using namespace std;
#define int long long
using Iter = map<int,int>::iterator;
const int MOD = 1e9+7;

int n,ans;
map<int,int>mp;

int power(int a,int b){
    int ans=1;
    while(b){
        if(b&1){
            ans=(ans*a)%MOD;
        }
        b>>=1;
        a=(a*a)%MOD;
    }
    return ans;
}

int cross(Iter a,Iter b,Iter c){
    return (b->first-a->first)*(c->second-b->second)
          -(b->second-a->second)*(c->first-b->first);
}

int calc(Iter a,Iter b){
    // 不存在后继，说明没有这条边
    if(b==mp.end()){
        return 0;
    }

    int n=b->first-a->first;     // 可用的分钟数
    int m=b->second-a->second;   // 需要制作的数量
    int q=m/n,r=m%n;

    // r 分钟制作 q+1 个，剩余 n-r 分钟制作 q 个
    // q=0 时，只有 r 分钟需要消耗能量
    if(q==0){
        return r;
    }

    // (n-r)*3^(q-1)+r*3^q
    return (n+2*r)%MOD*power(3,q-1)%MOD;
}

Iter del(Iter it){
    Iter l=prev(it),r=next(it);

    // 删除旧边 l -> it、it -> r
    // 加入新边 l -> r
    ans=(ans-calc(l,it)-calc(it,r)
         +calc(l,r)+2*MOD)%MOD;

    mp.erase(it);
    return r;
}

void add(int x,int y){
    Iter r=mp.lower_bound(x);
    if(r!=mp.end() && r->first==x){
        if(r->second>=y){
            return ;
        }
        r=del(r);
    }

    Iter l=prev(r);
    if(l->second>=y){
        return ;
    }

    while(r!=mp.end()&&r->second<=y){
        r=del(r);
    }

    mp[x]=y;
    Iter it=mp.find(x);

    ans=(ans-calc(l,r)+calc(l,it)+calc(it,r)+MOD)%MOD;

    if(r!=mp.end() && cross(l,it,r)>=0){
        del(it);
        return ;
    }

    while(l!=mp.begin()&&cross(prev(l),l,it)>=0){
        del(l);
        l=prev(it);
    }
    while(r!=mp.end() && next(r)!=mp.end() && cross(it,r,next(r))>=0){
        r=del(r);
    }
}

signed main()
{
    int n;
    cin>>n;
    mp[0]=0;
    while(n--){
        int x,y;
        cin>>x>>y;
        add(x,y);
        cout<<ans<<endl;
    }
    return 0;
}
