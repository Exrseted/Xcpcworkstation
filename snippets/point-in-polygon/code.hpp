#pragma once
#include "geo-vec/code.hpp"
inline int in(const vec& p,vector<vec>& A) {
    int fl=0;
    int n=A.size();
    // 必须要有闭合边
    fu(i,0,n-2){
        vec a=A[i];
        vec b=A[i+1];
        db tmp=(p-a)*(p-b);
        if(tmp==0&&((p-a)&(p-b))<=0){//在边上
            return 2; 
        }
        if(a.y>b.y)swap(a,b);
        if(p.y>=a.y&&p.y<b.y){
            if((a-p)*(b-p)>0){
                fl^=1;
            }
        }
    }
    return fl;
}
