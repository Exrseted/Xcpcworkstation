#pragma once
#include "geo-vec/code.hpp"
inline int area(const vector<vec> &p){
    int n=p.size()-1;
    __int128 ans=0;
    fu(i,1,n){
        ans=ans+(__int128)(p[i]*p[i-1]);
    }
    //ans=ans+(p[1]*p[n]);  没有闭合边时加上
    if(ans<0)ans=-ans;
    return ans;
}
