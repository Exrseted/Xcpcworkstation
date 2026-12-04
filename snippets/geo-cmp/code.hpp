#pragma once
#include "geo-vec/code.hpp"
inline int cmp(vec x,vec y){//凸包
    if(x.x==y.x)return x.y<y.y; 
    return x.x<y.x;
};  
inline int pos(vec x){
    return (x.x>0||(x.x==0&&x.y>0));
}
inline int cmp1(vec x,vec y){//闵可夫斯基和
    int tmp=x*y;
    if(pos(x)!=pos(y))return pos(x)>pos(y);
    return tmp>0;
}
