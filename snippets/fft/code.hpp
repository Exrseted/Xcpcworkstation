#pragma once
#include "complex-num/code.hpp"
cp a[N],b[N];
int tr[N];
inline void FFT(cp *f,int inv){
    fu(i,0,n-1){
        if(i<tr[i])swap(f[i],f[tr[i]]);
    }
    for(int p=2;p<=n;p<<=1){
        int len=p>>1;
        cp wk(cos(2.0*pi/p),sin(2.0*pi/p)*inv);
        for(int i=0;i<n;i+=p){
            cp tmp(1,0);
            fu(j,i,i+len-1){
                cp t=tmp*f[j+len];
                f[j+len]=f[j]-t;
                f[j]=f[j]+t;
                tmp=tmp*wk;
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    n=read();m=read();
    fu(i,0,n)a[i].x=read();
    fu(i,0,m)b[i].x=read();
    for(m+=n,n=1;n<=m;n<<=1);
    fu(i,0,n-1)
        tr[i]=(tr[i>>1]>>1)|((i&1)?n>>1:0);
    FFT(a,1);FFT(b,1);
    fu(i,0,n-1)a[i]=a[i]*b[i];
    FFT(a,-1);
    fu(i,0,m)cout<<(int)(a[i].x/n+0.49)<<' ';
    return 0;
}
