#include <bits/stdc++.h>
#include <cassert>
using namespace std;
#define int long long
#define fu(a,b,c) for(int a=b;a<=c;a++)
#define fd(a,b,c) for(int a=b;a>=c;a--)
const int mod=1e9+7;
inline int pw(int a,int k){
    int ans=1;
    a=(a%mod+mod)%mod;
    while(k){
        if(k&1)ans=ans*a%mod;
        a=a*a%mod;k>>=1;
    }
    return ans;
}
#include "code.hpp"

// 取模版杜教筛辅助（用于 n=1e10 的大范围测试，与 block-sieve 逻辑一致）
static BS du_s_mod(const BS &H,const BS &G,const vector<int> &F_pre){
    int n=H.n,s=H.s;
    if(n==0)return BS(0);
    int B=(int)F_pre.size()-1;
    BS F(n);
    fu(i,1,s)F.sm[i]=F_pre[i];
    auto get_F=[&](int x)->int{return x<=B?F_pre[x]:F.lr[n/x];};
    int G1=pw((G.get(1)%mod+mod)%mod,mod-2);
    fd(k,s,1){
        int m=n/k;
        if(m<=B){F.lr[k]=F_pre[m];continue;}
        int a=isqrt(m),s1=0,s2=0;
        fu(i,1,a)(s1+=(F_pre[i]-F_pre[i-1]+mod)%mod*G(m/i)%mod)%=mod;
        fu(i,2,a)(s2+=(G.get(i)%mod+mod)%mod*get_F(m/i)%mod)%=mod;
        F.lr[k]=(H(m)-s1-s2+F_pre[a]*G(a)%mod+mod*2)%mod*G1%mod;
    }
    return F;
}

signed main(){
    const int M=100000;
    vector<int> pri,vis(M+1),ip(M+1),sum_ip(M+1),sum_ip_raw(M+1);
    vector<int> f1(M+1),sf1(M+1),f2(M+1),sf2(M+1),low_pe(M+1),low_e(M+1);
    ip[1]=1;sum_ip[1]=1;sum_ip_raw[1]=1;
    f1[1]=1;sf1[1]=1;f2[1]=1;sf2[1]=1;
    low_pe[1]=1;low_e[1]=0;
    fu(i,2,M){
        if(!vis[i]){
            pri.push_back(i);
            ip[i]=i*(i-1);
            low_pe[i]=i;low_e[i]=1;
            f1[i]=i%mod*(i-1)%mod;
            f2[i]=i%mod; // f2(p^e) = p^e + e^2 - 1, f2(p) = p
        }
        for(int p:pri){
            int nxt=p*i;
            if(nxt>M)break;
            vis[nxt]=1;
            if(i%p==0){
                ip[nxt]=ip[i]*p*p;
                low_pe[nxt]=low_pe[i]*p;
                low_e[nxt]=low_e[i]+1;
                if(low_pe[nxt]==nxt){
                    int pe=nxt%mod,e=low_e[nxt];
                    f1[nxt]=pe*(pe-1+mod)%mod;
                    f2[nxt]=(pe+e*e-1)%mod;
                }else{
                    f1[nxt]=f1[low_pe[nxt]]*f1[nxt/low_pe[nxt]]%mod;
                    f2[nxt]=f2[low_pe[nxt]]*f2[nxt/low_pe[nxt]]%mod;
                }
                break;
            }else{
                ip[nxt]=ip[p]*ip[i];
                low_pe[nxt]=p;low_e[nxt]=1;
                f1[nxt]=f1[p]*f1[i]%mod;
                f2[nxt]=f2[p]*f2[i]%mod;
            }
        }
        sum_ip_raw[i]=sum_ip_raw[i-1]+ip[i];
        sum_ip[i]=(sum_ip[i-1]+ip[i]%mod)%mod;
        sf1[i]=(sf1[i-1]+f1[i])%mod;
        sf2[i]=(sf2[i-1]+f2[i])%mod;
    }

    int inv2=(mod+1)/2,inv6=(mod+1)/6;
    auto f1_pe=[&](int p,int e){int pe=pw(p,e);return pe*(pe-1+mod)%mod;};
    auto g1_pe=[&](int p,int e){return pw(p,2*e-1)*(p-1)%mod;};

    // 1. 直接配合 block-sieve 的无模 du_s 验证中小规模 n（含边界 n=0,1）
    for(int n:{0LL,1LL,2LL,3LL,4LL,10LL,36LL,1000LL,5000LL}){
        if(n==0){
            assert(pn_sieve(0,pri,[](int){return 0LL;},f1_pe,g1_pe)==0);
            continue;
        }
        int B=max(isqrt(n),min(n,300LL));
        vector<int> pre_raw(sum_ip_raw.begin(),sum_ip_raw.begin()+B+1);
        auto H=BS::pref(n,[](int x){return x*(x+1)*(2*x+1)/6;});
        auto G=BS::pref(n,[](int x){return x*(x+1)/2;});
        auto F=du_s(H,G,pre_raw);
        assert(pn_sieve(n,pri,F,f1_pe,g1_pe)==sf1[n]);
    }

    // 2. 洛谷 P5325 样例与大数据：n=10 -> 263, n=1e10 -> 214492138
    assert(sf1[10]==263LL);
    {
        int n=10000000000LL;
        auto H=BS::pref(n,[&](int x){x%=mod;return x*(x+1)%mod*(2*x+1)%mod*inv6%mod;});
        auto G=BS::pref(n,[&](int x){x%=mod;return x*(x+1)%mod*inv2%mod;});
        auto F=du_s_mod(H,G,sum_ip);
        assert(pn_sieve(n,pri,F,f1_pe,g1_pe)==214492138LL);
    }

    // 3. O(1) 拟合函数直接传入 lambda：f2(p^e) = p^e + e^2 - 1, g = id
    auto G_id=[&](int x){x%=mod;return x*(x+1)%mod*inv2%mod;};
    auto f2_pe=[&](int p,int e){return (pw(p,e)+e*e-1)%mod;};
    auto g2_pe=[&](int p,int e){return pw(p,e);};
    for(int n:{1LL,4LL,12LL,1000LL,99991LL,100000LL}){
        assert(pn_sieve(n,pri,G_id,f2_pe,g2_pe)==sf2[n]);
    }
    return 0;
}
