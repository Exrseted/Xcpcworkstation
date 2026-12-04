#pragma once
#include "geo-vec/code.hpp"
/*
 最小圆覆盖（整点）—— 精确整数版（备选）
 输入：第一行 n，接下来 n 行每行两个整数 x y
 （|x|,|y| <= 1e9 内不会溢出）
 输出：第一行半径（10 位小数），第二行圆心
 与 MinCircle.cpp 同一算法，
  但“点在圆内”全程 i128 整数判定，没有 eps，
 超大坐标 + 三点近共线时也不会掉精度
 */
//整数坐标下的 128 位中间量，坐标 |x| <= 1e9 时不会溢出
inline i128 dot128(vec u,vec v){
    return (i128)u.x*v.x+(i128)u.y*v.y;
}
inline i128 cross128(vec u,vec v){
    return (i128)u.x*v.y-(i128)u.y*v.x;
}
inline i128 len128(vec u){
    return (i128)u.x*u.x+(i128)u.y*u.y;
}
/*
 三点定圆判定（模板 in_cir 的同一式子，中间量用 i128）
 返回：0 在圆外 / 1 在圆内或圆上 / 2 与 A,B,C 共圆
 A,B,C 共线时返回 0
 */
inline int in_cir(vec A,vec B,vec C,vec D){
    i128 tmp=cross128(B-A,C-A);
    if(tmp==0)return 0;
    vec ad=A-D,bd=B-D,cd=C-D;
    i128 det= len128(ad)*cross128(bd,cd)
                 -len128(bd)*cross128(ad,cd)
                 +len128(cd)*cross128(ad,bd);
    if(det==0)return 2;
    if(tmp>0)
        return det>=0;
    else
        return det<=0;
}
/*
 最小圆覆盖的当前状态：圆由 1/2/3 个整点唯一确定
 全程整数判定“点在圆内”，没有 eps
 cnt==3 时保证 a,b,c 不共线
 */
struct min_cir{
    int cnt=0;   // 0:空 1:一个点 2:以ab为直径 3:abc的外接圆
    vec a,b,c;
    inline bool inside(vec q)const{//q 是否在当前圆内(含边界)
        if(cnt==0)return 0;//空圆不包含任何点
        if(cnt==1)return q.x==a.x&&q.y==a.y;
        //直径圆:角AQB为直角或钝角
        if(cnt==2)return dot128(q-a,q-b)<=0;
        
        return in_cir(a,b,c,q)!=0;
    }
    inline void set1(vec p){cnt=1;a=p;}
    inline void set2(vec p,vec q){cnt=2;a=p;b=q;}
    inline void set3(vec p,vec q,vec r){
        if(cross128(q-p,r-p)==0){//共线:退化成最远点对的直径圆
            cnt=2;a=p;b=q;
            if(len128(r-p)>len128(b-a))a=p,b=r;
            if(len128(r-q)>len128(b-a))a=q,b=r;
            return;
        }
        cnt=3;a=p;b=q;c=r;
    }
};
/* 随机增量法,期望 O(n);传入的 p 会被打乱 */
inline void solve(vector<vec>&p,min_cir &o){
    o.cnt=0;
    int n=p.size();
    if(!n)return;
    mt19937 rng((ull)chrono::steady_clock::now()
                            .time_since_epoch().count());
    shuffle(p.begin(),p.end(),rng);
    fu(i,0,n-1){
        if(o.inside(p[i]))continue;
        o.set1(p[i]);//圆上目前只有 p[i]
        fu(j,0,i-1){
            if(o.inside(p[j]))continue;
            o.set2(p[i],p[j]);//p[i],p[j] 在圆上
            fu(k,0,j-1){
                if(o.inside(p[k]))continue;
                o.set3(p[i],p[j],p[k]);//三点定圆
            }
        }
    }
}
/* 由状态还原圆心和半径,只用 long double 做最后的除法与开方 */
inline void get(const min_cir &o,ld &cx,ld &cy,ld &r){
    if(o.cnt<=1){
        cx=o.a.x;cy=o.a.y;r=0;
        return;
    }
    if(o.cnt==2){
        cx=((ld)o.a.x+(ld)o.b.x)/2;
        cy=((ld)o.a.y+(ld)o.b.y)/2;
        r=sqrtl((ld)len128(o.b-o.a))/2;
        return;
    }
    //三点定圆:圆心 = A + (Nx/D, Ny/D)
    vec A=o.a,B=o.b,C=o.c;
    vec b=B-A,c=C-A;
    i128 cr=cross128(b,c);     //非 0
    i128 nb=len128(b),nc=len128(c);
    i128 Nx=nb*c.y-nc*b.y;
    i128 Ny=b.x*nc-c.x*nb;
    i128 D=2*cr;
    if(D<0)D=-D,Nx=-Nx,Ny=-Ny;
    cx=(ld)A.x+(ld)Nx/(ld)D;
    cy=(ld)A.y+(ld)Ny/(ld)D;
    //半径 = |B-O|,差向量为 (Mx/D, My/D)
    i128 Mx=(i128)b.x*D-Nx;
    i128 My=(i128)b.y*D-Ny;
    ld lx=(ld)Mx/(ld)D,ly=(ld)My/(ld)D;
    r=sqrtl(lx*lx+ly*ly);
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int n;
    cin>>n;
    vector<vec> p(n);
    fu(i,0,n-1)cin>>p[i].x>>p[i].y;
    min_cir o;
    solve(p,o);
    ld cx,cy,r;
    get(o,cx,cy,r);
    if(fabsl(cx)<5e-13)cx=0;
    if(fabsl(cy)<5e-13)cy=0;
    if(fabsl(r)<5e-13)r=0;
    printf("%.10Lf\n",r);//第一行:半径
    printf("%.10Lf %.10Lf\n",cx,cy);//第二行:圆心
    return 0;
}
