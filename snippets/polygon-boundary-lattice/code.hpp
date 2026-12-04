#pragma once
#include "geo-vec/code.hpp"
inline int get_B(vector<vec> &p){
    int ans=0;
    int n=p.size()-1;
    fu(i,1,n){
        vec d=p[i]-p[i-1];
        (ans+=__gcd(abs(d.x),abs(d.y)))%=mod;
    }
    return ans;
}
