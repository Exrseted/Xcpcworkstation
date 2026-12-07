#include <bits/stdc++.h>
#include <cassert>
using namespace std;
#define int long long
#define fu(a,b,c) for(int a=b;a<=c;a++)
#define fd(a,b,c) for(int a=b;a>=c;a--)
const int mod=1e9+7;
#include "code.hpp"

signed main(){
    // 预处理 M 以内两种积性函数的精确前缀和用于对拍：
    //   f1(p^c) = p^c * (p^c - 1)   (洛谷 P5325)
    //   f2(p^c) = p xor c           (LOJ 6053，含 p=2 例外)
    const int M=50000;
    vector<int> pri_all,vis(M+1),low_pe(M+1),low_e(M+1);
    vector<int> f1(M+1),sf1(M+1),f2(M+1),sf2(M+1);
    f1[1]=sf1[1]=f2[1]=sf2[1]=1;
    low_pe[1]=1;low_e[1]=0;
    fu(i,2,M){
        if(!vis[i]){
            pri_all.push_back(i);
            low_pe[i]=i;low_e[i]=1;
            int v=i%mod;
            f1[i]=v*subm(v,1)%mod;
            f2[i]=(i^1)%mod;
        }
        for(int p:pri_all){
            int nxt=p*i;
            if(nxt>M)break;
            vis[nxt]=1;
            if(i%p==0){
                low_pe[nxt]=low_pe[i]*p;
                low_e[nxt]=low_e[i]+1;
                if(low_pe[nxt]==nxt){
                    int pe=nxt%mod,e=low_e[nxt];
                    f1[nxt]=pe*subm(pe,1)%mod;
                    f2[nxt]=(p^e)%mod;
                }else{
                    f1[nxt]=f1[low_pe[nxt]]*f1[nxt/low_pe[nxt]]%mod;
                    f2[nxt]=f2[low_pe[nxt]]*f2[nxt/low_pe[nxt]]%mod;
                }
                break;
            }else{
                low_pe[nxt]=p;low_e[nxt]=1;
                f1[nxt]=f1[p]*f1[i]%mod;
                f2[nxt]=f2[p]*f2[i]%mod;
            }
        }
        sf1[i]=addm(sf1[i-1],f1[i]);
        sf2[i]=addm(sf2[i-1],f2[i]);
    }

    const int inv2=(mod+1)/2,inv6=(mod+1)/6;

    // 1. 验证完整流程函数 min25_solve（P5325 中小规模 + 边界 + 1e10）
    assert(min25_solve(0)==0);
    for(int n:{1LL,2LL,3LL,4LL,10LL,25LL,36LL,100LL,1000LL,9973LL,50000LL}){
        assert(min25_solve(n)==sf1[n]);
    }
    assert(min25_solve(10)==263LL);
    assert(min25_solve(10000000000LL)==214492138LL);

    // 2. 同时验证 sol_dfs 与 sol_dp 在所有块筛点上完全正确（P5325）
    for(int n:{1LL,4LL,16LL,100LL,12345LL,50000LL}){
        int s=isqrt(n);
        vector<bool> v(s+1,false);
        vector<int> pri={1},sp1={0},sp2={0},spf={0};
        fu(i,2,s){
            if(!v[i]){
                pri.push_back(i);
                int p=i%mod,p2=p*p%mod;
                sp1.push_back(addm(sp1.back(),p));
                sp2.push_back(addm(sp2.back(),p2));
                spf.push_back(subm(sp2.back(),sp1.back()));
            }
            fu(j,1,(int)pri.size()-1){
                int p=pri[j],nxt=p*i;
                if(nxt>s)break;
                v[nxt]=true;
                if(i%p==0)break;
            }
        }
        BS G1=BS::pref(n,[&](int x){x%=mod;return subm(x*(x+1)%mod*inv2%mod,1);});
        BS G2=BS::pref(n,[&](int x){x%=mod;return subm(x*(x+1)%mod*(2*x+1)%mod*inv6%mod,1);});
        pri_sum(G1,pri,[](int x){return x%mod;},sp1);
        pri_sum(G2,pri,[](int x){x%=mod;return x*x%mod;},sp2);
        BS Fp(n);
        fu(i,1,s)Fp.sm[i]=subm(G2.sm[i],G1.sm[i]);
        fu(i,1,s)if(n/i>s)Fp.lr[i]=subm(G2.lr[i],G1.lr[i]);
        auto f_pe=[](int,int,int pw){int t=pw%mod;return t*subm(t,1)%mod;};

        int ans_dfs=sol_dfs(Fp,pri,spf,f_pe);
        assert(ans_dfs==sf1[n]);
        sol_dp(Fp,pri,spf,f_pe);
        // 检查所有整除分块点
        fu(i,1,s)assert(Fp(i)==sf1[i]);
        fu(i,1,s)assert(Fp(n/i)==sf1[n/i]);
    }

    // 3. 验证 LOJ 6053（含 p=2 例外修补，同时测 sol_dfs 与 sol_dp）
    for(int n:{1LL,2LL,3LL,4LL,10LL,100LL,10000LL,50000LL}){
        int s=isqrt(n);
        vector<bool> v(s+1,false);
        vector<int> pri={1},sp0={0},sp1={0},spf={0};
        fu(i,2,s){
            if(!v[i]){
                pri.push_back(i);
                sp0.push_back(addm(sp0.back(),1));
                sp1.push_back(addm(sp1.back(),i%mod));
                spf.push_back(addm(spf.back(),(i^1)%mod));
            }
            fu(j,1,(int)pri.size()-1){
                int p=pri[j],nxt=p*i;
                if(nxt>s)break;
                v[nxt]=true;
                if(i%p==0)break;
            }
        }
        BS G0=BS::pref(n,[&](int x){return subm(x%mod,1);});
        BS G1=BS::pref(n,[&](int x){x%=mod;return subm(x*(x+1)%mod*inv2%mod,1);});
        pri_sum(G0,pri,[](int){return 1LL;},sp0);
        pri_sum(G1,pri,[](int x){return x%mod;},sp1);
        BS Fp(n);
        fu(i,1,s){
            Fp.sm[i]=subm(G1.sm[i],G0.sm[i]);
            if(i>=2)Fp.sm[i]=addm(Fp.sm[i],2);
        }
        fu(i,1,s){
            int m=n/i;
            if(m>s){
                Fp.lr[i]=subm(G1.lr[i],G0.lr[i]);
                if(m>=2)Fp.lr[i]=addm(Fp.lr[i],2);
            }
        }
        auto f_pe=[](int p,int c,int){return (p^c)%mod;};
        assert(sol_dfs(Fp,pri,spf,f_pe)==sf2[n]);
        sol_dp(Fp,pri,spf,f_pe);
        assert(Fp(n)==sf2[n]);
    }

    // 4. 单独验证 pri_sum 求质数个数 pi(n)
    {
        int n=1000000LL,s=isqrt(n);
        vector<bool> v(s+1,false);
        vector<int> pri={1},sp0={0};
        fu(i,2,s){
            if(!v[i])pri.push_back(i),sp0.push_back(addm(sp0.back(),1));
            fu(j,1,(int)pri.size()-1){
                int p=pri[j],nxt=p*i;
                if(nxt>s)break;
                v[nxt]=true;
                if(i%p==0)break;
            }
        }
        BS G0=BS::pref(n,[&](int x){return subm(x%mod,1);});
        pri_sum(G0,pri,[](int){return 1LL;},sp0);
        assert(G0(100)==25LL);
        assert(G0(1000000)==78498LL);
    }

    return 0;
}
