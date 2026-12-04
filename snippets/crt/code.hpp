#pragma once
#include "exgcd/code.hpp"
nn=read();
__int128 tmp=1;
fu(i,1,nn){
    n[i]=read();// x mod n[i] = a[i]
    a[i]=read();
    tmp*=n[i];
}
__int128 ans=0;
fu(i,1,nn){
    m[i]=tmp/n[i];
    int x,y;
    exgcd(m[i],n[i],x,y);//求 m[i]^-1
    int c=(__int128)m[i]*x%tmp;
    ans=(ans+(__int128)c*a[i]%tmp+tmp)%tmp;
}
