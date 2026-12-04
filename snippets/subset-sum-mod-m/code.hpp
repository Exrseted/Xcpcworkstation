#pragma once
// 前置条件：m | n（否则公式不成立），n = R-L+1
int ans=0;
int n=R-L+1;
int u=m;
while(u%2==0)u>>=1;
for(int i=1;i*i<=u;i++){
    if(u%i)continue;
    ans=(ans+pw(2,n/u*i)*phi[u/i]%mod)%mod;
    int j=u/i;
    if(i!=j)
        ans=(ans+pw(2,n/u*j)*phi[u/j]%mod)%mod;
}
ans=ans*pw(m,mod-2)%mod;
