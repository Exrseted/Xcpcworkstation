#pragma once
#include "geo-vec/code.hpp"
//必须是不闭合凸包（可能在边上）
inline bool in_hull(const vector<vec>&h,vec q){
    int n=h.size();
    if(!n)return 0;
    if(n==1)
        return q.x==h[0].x&&q.y==h[0].y;
    if(n==2)
        return (h[1]-h[0])*(q-h[0])==0&&
                    ((q-h[0])&(q-h[1]))<=0;
    vec p=h[0];
    if((h[1]-p)*(q-p)<0||(h[n-1]-p)*(q-p)>0)
        return 0;
    int l=1,r=n-1,pos=1;
    while(l<=r){
        int mid=l+r>>1;
        if((h[mid]-p)*(q-p)>=0){
            pos=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    if(pos==n-1)return ((q-p)&(q-h[pos]))<=0;
    return (h[pos+1]-h[pos])*(q-h[pos])>=0;
}
//严格（与上面的版本重名，改名为 in_hull_strict，按需选用）
inline bool in_hull_strict(const vector<vec>&h,vec q){
    int n=h.size();
    if(n<3)return 0;
    vec p=h[0];
    if((h[1]-p)*(q-p)<=0||(h[n-1]-p)*(q-p)>=0)
        return 0;
    int l=1,r=n-1,pos=1;
    while(l<=r){
        int mid=(l+r)>>1;
        if((h[mid]-p)*(q-p)>=0){
            pos=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    return (h[pos+1]-h[pos])*(q-h[pos])>0;
}
