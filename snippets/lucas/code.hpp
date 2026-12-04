#pragma once
// Lucas 定理：C(n,k) mod p（p 为素数，p 较小）
// 注意：不能用 Binom.cpp 里的 fac/inv（那是模全局 mod 的），这里单独算
inline int C_mod(int n,int m,int p){
    if(n<m||m<0) return 0;
    long long a=1,b=1;
    fu(i,1,m){
        a=a*(n-m+i)%p;
        b=b*i%p;
    }
    return a*pw(b,p-2,p)%p;
}
inline int Lucas(int n,int k,int p){
    if(k==0) return 1;
    return (long long)C_mod(n%p,k%p,p)*Lucas(n/p,k/p,p)%p;
}
