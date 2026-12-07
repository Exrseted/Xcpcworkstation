#pragma once
#include "block-sieve/code.hpp"
// Min_25 筛（依赖 block-sieve 与全局 mod；pri 为 1-indexed，pri[0]=1）
inline int addm(int a,int b){ a+=b; return a>=mod?a-mod:a; }
inline int subm(int a,int b){ a-=b; return a<0?a+mod:a; }

// 第一步：G 初始传入 G_0(m)=sum_{i=2}^m g(i)（不含 1），筛完变为 sum_{2<=p<=m} g(p)
// g_p: 完全积性函数 g(p) mod mod；sp[k]=sum_{j=1}^k g(pri[j])（sp[0]=0）
template<class FuncG>
void pri_sum(BS &G,const vector<int> &pri,FuncG g_p,const vector<int> &sp){
    int n=G.n,s=G.s;
    int pcnt=(int)pri.size()-1;
    fu(k,1,pcnt){
        int p=pri[k],p2=p*p;
        int gp=g_p(p),pre=sp[k-1];
        fu(i,1,s){
            int m=n/i;
            if(m<=s||m<p2)break;
            int tmp=subm(G(m/p),pre);
            G.lr[i]=subm(G.lr[i],gp*tmp%mod);
        }
        fd(m,s,p2){
            int tmp=subm(G.sm[m/p],pre);
            G.sm[m]=subm(G.sm[m],gp*tmp%mod);
        }
    }
}

// 第二步（方式一）：直接 DFS 求 F_1(n)+1（单点求值，常数更小）
// Fp: F_prime(m)；spf[k]=sum_{j=1}^k f(pri[j])；f_pe(p, c, p^c) -> f(p^c) mod mod
template<class FuncF>
int sol_dfs(const BS &Fp,const vector<int> &pri,const vector<int> &spf,FuncF f_pe){
    int n=Fp.n;
    if(n<=0)return 0;
    int pcnt=(int)pri.size()-1;
    auto dfs=[&](auto &&self,int m,int k)->int{
        if(m<=1||(k<=pcnt&&m<pri[k]))return 0;
        int ans=subm(Fp(m),spf[k-1]);
        fu(i,k,pcnt){
            int p=pri[i];
            if(p>m/p)break;
            int pw=p;
            for(int c=1;pw<=m/p;c++){
                int nxt=pw*p;
                ans=(ans+f_pe(p,c,pw)*self(self,m/pw,i+1)+f_pe(p,c+1,nxt))%mod;
                pw=nxt;
            }
        }
        return ans;
    };
    return addm(dfs(dfs,n,1),1);
}

// 第二步（方式二）：倒序 DP，原地将 H 从 F_prime 还原为完整前缀和块筛（含 f(1)=1）
template<class FuncF>
void sol_dp(BS &H,const vector<int> &pri,const vector<int> &spf,FuncF f_pe){
    int n=H.n,s=H.s;
    if(n<=0)return;
    int pcnt=(int)pri.size()-1;
    fd(k,pcnt,1){
        int p=pri[k],p2=p*p;
        int spk=spf[k];
        auto cal=[&](int m)->int{
            int ans=0,pw=p;
            for(int c=1;pw<=m/p;c++){
                int nxt=pw*p;
                int tmp=subm(H(m/pw),spk);
                ans=(ans+f_pe(p,c,pw)*tmp+f_pe(p,c+1,nxt))%mod;
                pw=nxt;
            }
            return ans;
        };
        fu(i,1,s){
            int m=n/i;
            if(m<=s||m<p2)break;
            H.lr[i]=addm(H.lr[i],cal(m));
        }
        fd(m,s,p2){
            H.sm[m]=addm(H.sm[m],cal(m));
        }
    }
    fu(i,1,s)H.sm[i]=addm(H.sm[i],1);
    fu(i,1,s)if(n/i>s)H.lr[i]=addm(H.lr[i],1);
}

// 完整使用示例（P5325：f(p^c)=p^c(p^c-1)，f(p)=p^2-p）
inline int min25_solve(int n){
    if(n<=0)return 0;
    const int inv2=(mod+1)/2,inv6=(mod+1)/6;
    int s=isqrt(n);
    // 1. 线筛 <= sqrt(n) 的质数与前缀和
    vector<bool> vis(s+1,false);
    vector<int> pri={1},sp1={0},sp2={0},spf={0};
    fu(i,2,s){
        if(!vis[i]){
            pri.push_back(i);
            int p=i%mod,p2=p*p%mod;
            sp1.push_back(addm(sp1.back(),p));
            sp2.push_back(addm(sp2.back(),p2));
            spf.push_back(subm(sp2.back(),sp1.back()));
        }
        fu(j,1,(int)pri.size()-1){
            int p=pri[j],nxt=p*i;
            if(nxt>s)break;
            vis[nxt]=true;
            if(i%p==0)break;
        }
    }
    // 2. 第一步：各完全积性函数筛质数和
    BS G1=BS::pref(n,[&](int x){x%=mod;return subm(x*(x+1)%mod*inv2%mod,1);});
    BS G2=BS::pref(n,[&](int x){x%=mod;return subm(x*(x+1)%mod*(2*x+1)%mod*inv6%mod,1);});
    pri_sum(G1,pri,[](int x){return x%mod;},sp1);
    pri_sum(G2,pri,[](int x){x%=mod;return x*x%mod;},sp2);
    // 3. 合并 F_prime（有小质数例外时在此对 m>=2 补差）
    BS Fp(n);
    fu(i,1,s)Fp.sm[i]=subm(G2.sm[i],G1.sm[i]);
    fu(i,1,s)if(n/i>s)Fp.lr[i]=subm(G2.lr[i],G1.lr[i]);
    // 4. 第二步：sol_dfs（单点）或 sol_dp（完整块筛）二选一
    auto f_pe=[](int /*p*/,int /*c*/,int pw){
        int v=pw%mod;
        return v*subm(v,1)%mod;
    };
    // return sol_dfs(Fp,pri,spf,f_pe);
    sol_dp(Fp,pri,spf,f_pe);
    return Fp(n);
}
