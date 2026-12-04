#pragma once
#include "geo-vec/code.hpp"
#include "geo-cmp/code.hpp"
#include "convex-hull/code.hpp"
T=read();
vector<vec> ans; 
vec st;   
while(T--){
    n=read();
    vector<vec> a(n+1);
    fu(i,1,n){ 
        int x,y;x=read();y=read();
        a[i]={x,y};
    }
    a=hull(a);   
    //a.pop_back();  这里加不加存疑
    fu(i,0,a.size()-2)ans.push_back(a[i+1]-a[i]);
    st=st+a[0];
}
int tmp=0;
vector<vec> M;
sort(ans.begin(),ans.end(),cmp1);
for(auto v:ans){
    M.push_back(st);
    st=st+v;
}
M.push_back(st);
