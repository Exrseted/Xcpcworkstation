#pragma once
#include "geo-vec/code.hpp"
inline int on_seg(const vec& p,const vec& a,const vec& b){
    return ((p-a)*(p-b)==0)&&(((p-a)&(p-b))<=0);
}
inline int sig(int x){
    if(x<0) return -1;
    if(x>0) return 1;
    return 0;
}
vec cal(const vec& p1,const vec& p2,
            const vec& p3,const vec& p4){
    db c1=(p2-p1)*(p3-p1);
    db c2=(p2-p1)*(p4-p1);
    db c3=(p4-p3)*(p1-p3);
    db c4=(p4-p3)*(p2-p3);
    if(sig(c1)*sig(c2)<0&&sig(c3)*sig(c4)<0){
        double t=(double)c3/(c3-c4);
        db ix=p1.x+(p2.x-p1.x)*t;
        db iy=p1.y+(p2.y-p1.y)*t;
        return vec(ix, iy);
    }
    if(c1==0&&on_seg(p3,p1,p2)) return p3;
    if(c2==0&&on_seg(p4,p1,p2)) return p4;
    if(c3==0&&on_seg(p1,p3,p4)) return p1;
    if(c4==0&&on_seg(p2,p3,p4)) return p2;
    return vec(inf,inf);//不相交
}
