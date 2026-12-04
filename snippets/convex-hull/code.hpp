#pragma once
#include "geo-vec/code.hpp"
#include "geo-cmp/code.hpp"
inline vector<vec> hull(vector<vec> &p){
    //传入 1-index 输出 0-index 且有闭合点
    int n=(int)p.size()-1;
    int top=0;
    sort(p.begin()+1,p.end(),cmp);
    vector<int> vis(n+1),stk(n+5);
    stk[++top]=1;
    fu(i,2,n){
        while(top>=2&&
        ((p[stk[top]]-p[stk[top-1]])*(p[i]-p[stk[top]]))<=0)
            vis[stk[top--]]=0;
        vis[i]=1;stk[++top]=i;
    }
    int tmp=top;
    fd(i,n-1,1){
        if(vis[i])continue;
        while(top>tmp&&
        ((p[stk[top]]-p[stk[top-1]])*(p[i]-p[stk[top]]))<=0)
            vis[stk[top--]]=0;
        vis[i]=1;stk[++top]=i;
    }
    vector<vec> as;
    fu(i,1,top)as.push_back(p[stk[i]]);
    return as;
}
