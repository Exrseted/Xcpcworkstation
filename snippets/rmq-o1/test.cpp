#include <algorithm>
#include <cassert>
#include <initializer_list>
#include <random>
#include <utility>
#include <vector>
using namespace std;
#define fu(a,b,c) for(int a=b;a<=c;a++)
#ifndef __GLIBCXX__
inline int __lg(int x){return 31-__builtin_clz(x);}
#endif
#include "code.hpp"

void check_all(const vector<int>& v){
    RMQ rmq(v);
    int n=(int)v.size();
    for(int l=0;l<n;++l){
        int mx=v[l];
        for(int r=l;r<n;++r){
            if(v[r]>mx) mx=v[r];
            assert(rmq.qu(l,r)==mx);
        }
    }
}

int main(){
    mt19937 rng(20261216);

    // 1. 边界规模与特殊序列
    check_all({42});
    check_all({-5,-1,-10,0,7});
    for(int n:{1,15,16,17,31,32,33,48,63,64,65,129}){
        vector<int> v(n);
        for(int i=0;i<n;++i) v[i]=uniform_int_distribution<int>(-1000000,1000000)(rng);
        check_all(v);
    }

    // 2. 全相等、严格递增、严格递减
    {
        vector<int> eq(80,7),inc(80),dec(80);
        for(int i=0;i<80;++i) inc[i]=i,dec[i]=80-i;
        check_all(eq);
        check_all(inc);
        check_all(dec);
    }

    // 3. 较大规模随机查询与普通 ST 表对拍
    {
        int n=50000;
        vector<int> v(n);
        for(int i=0;i<n;++i) v[i]=uniform_int_distribution<int>(0,1000000000)(rng);
        RMQ rmq(v);
        int lg=__lg(n)+1;
        vector<vector<int>> st(lg,vector<int>(n));
        st[0]=v;
        for(int k=1;k<lg;++k)
            for(int i=0;i+(1<<k)<=n;++i)
                st[k][i]=max(st[k-1][i],st[k-1][i+(1<<(k-1))]);
        auto brute=[&](int l,int r){
            int k=__lg(r-l+1);
            return max(st[k][l],st[k][r-(1<<k)+1]);
        };
        for(int i=0;i<50000;++i){
            int l=uniform_int_distribution<int>(0,n-1)(rng);
            int r=uniform_int_distribution<int>(0,n-1)(rng);
            if(l>r) swap(l,r);
            assert(rmq.qu(l,r)==brute(l,r));
        }
        assert(rmq.qu(0,n-1)==brute(0,n-1));
    }

    return 0;
}
