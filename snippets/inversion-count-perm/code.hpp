#pragma once
#include "binom-precompute/code.hpp"
//O(n sq)求单个c(n,m)
vector<int>c(n+1,0);
vector<int>pre(n+1,0),cur(n+1,0);
pre[0]=1;
c[0]=1;
for(int k=1;1LL*k*(k+1)/2<=n;++k){
    fill(cur.begin(),cur.end(),0);
    int start=k*(k+1)/2;
    for(int j=start;j<=n;++j){
        int val=cur[j-k]+pre[j-k];
        if(j>=m+1)val-=pre[j-m-1];
        cur[j]=(val%mod+mod)%mod;
        if(k&1)c[j]=(c[j]-cur[j]+mod)%mod;
        else c[j]=(c[j]+cur[j])%mod;
    }
    pre.swap(cur);
}
int ans=0;
for(int j=0;j<=n;++j){
    ans=(ans+c[j]*C(n-j+m-1,m-1))%mod;
}
//O(nm)
int m=n*(n-1)/2;
vector<int> dp(m+1,0),ndp(m+1,0);
dp[0]=1;
int lim=0;
fu(i,2,n){
    int nlim=lim+i-1;
    int sum=0;
    fu(j,0,nlim){
        if(j<=lim){
            sum+=dp[j];
            if(sum>=mod) sum-=mod;
        }
        if(j>=i){
            sum-=dp[j-i];
            if(sum<0) sum+=mod;
        }
        ndp[j]=sum;
    }
    dp.swap(ndp);
    lim=nlim;
}
