#include <algorithm>
#include <cassert>
#include <cmath>
#include <random>
#include <utility>
#include <vector>
using namespace std;
using db=double;
#include "code.hpp"

int main(){
    // 1. 洛谷 P4097 样例（含强制在线解码）
    {
        const int m1=1e9,m2=39989;
        Lichao seg(m2);
        int lastans=0;
        vector<tuple<int,int,int,int,int>> ops={
            {1,8,5,10,8},
            {1,6,7,2,6},
            {0,2,0,0,0},
            {0,9,0,0,0},
            {1,4,7,6,7},
            {0,5,0,0,0}
        };
        vector<int> outs;
        for(auto [op,a,b,c,d]:ops){
            if(op==1){
                int x0=(a+lastans-1)%m2+1;
                int y0=(b+lastans-1)%m1+1;
                int x1=(c+lastans-1)%m2+1;
                int y1=(d+lastans-1)%m1+1;
                seg.insert(x0,y0,x1,y1);
            }
            else{
                int x=(a+lastans-1)%m2+1;
                lastans=seg.query(x);
                outs.push_back(lastans);
            }
        }
        assert((outs==vector<int>{2,0,3}));
    }

    // 2. 竖直线段与同值最小 id 边界
    {
        Lichao seg(20);
        seg.insert(5,3,5,10);
        seg.insert(5,10,10,10);
        assert(seg.query(5)==1);
        assert(seg.query(6)==2);
        assert(seg.query(4)==0);
    }

    // 3. 随机线段与精确有理数暴力对拍
    mt19937 rng(20261216);
    struct Seg{int x0,y0,x1,y1,id;};
    for(int tc=0;tc<80;++tc){
        Lichao lc(200);
        vector<Seg> segs;
        for(int i=1;i<=100;++i){
            int x0=rng()%200+1,x1=rng()%200+1;
            int y0=rng()%1000000000+1,y1=rng()%1000000000+1;
            lc.insert(x0,y0,x1,y1);
            if(x0>x1) swap(x0,x1),swap(y0,y1);
            segs.push_back({x0,y0,x1,y1,i});
            int x=rng()%200+1;
            int best=0;
            __int128 bnum=0,bden=1;
            for(auto &s:segs){
                if(x<s.x0||x>s.x1) continue;
                __int128 num,den;
                if(s.x0==s.x1){ num=max(s.y0,s.y1); den=1; }
                else{ den=s.x1-s.x0; num=(__int128)s.y0*den+(__int128)(s.y1-s.y0)*(x-s.x0); }
                if(!best||num*bden>bnum*den||(num*bden==bnum*den&&s.id<best)){
                    best=s.id; bnum=num; bden=den;
                }
            }
            assert(lc.query(x)==best);
        }
    }
    return 0;
}
