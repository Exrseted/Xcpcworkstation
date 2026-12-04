#pragma once
// 组合数预处理（模全局 mod，要求 mod 为素数且 N-5 < mod）
inline void init(){
    fac[0]=inv[0]=1;
    fu(i,1,N-5)fac[i]=fac[i-1]*i%mod;
    inv[N-5]=pw(fac[N-5],mod-2);
    fd(i,N-6,1)inv[i]=inv[i+1]*(i+1)%mod;
}
inline int C(int n,int m){
    if(n<m||m<0) return 0;
    return fac[n]*inv[n-m]%mod*inv[m]%mod;
}
