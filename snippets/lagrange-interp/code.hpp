#pragma once
#include "binom-precompute/code.hpp"
// p: x  f[i]: 点值  ans: f(x)
vector<int> pre(cnt+5,1),suf(cnt+5,1);
pre[0]=p%mod;
fu(i,1,cnt)pre[i]=pre[i-1]*(p-i%mod+mod)%mod;
suf[cnt]=(p-cnt+mod)%mod;
fd(i,cnt-1,0)suf[i]=suf[i+1]*(p-i%mod+mod)%mod;
int ans=0;
fu(i,0,cnt){
    int pp=(i?pre[i-1]:1);
    int tmp=f[i]*pp%mod*suf[i+1]%mod;
    int iv=inv[i]*inv[cnt-i]%mod;//阶乘逆元
    if((cnt-i)&1)iv=mod-iv;
    ans=(ans+tmp*iv%mod)%mod;
}
ans=(ans+mod)%mod;
