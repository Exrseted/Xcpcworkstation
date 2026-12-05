#pragma once
#include "block-sieve/code.hpp"
// Powerful Number 筛：求 sum_{i=1}^n f(i) mod mod
// 前提：f、g 为积性函数且对所有素数 p 满足 g(p)=f(p)，令 f = g * h
// 参数：
//   pri   : 有序素数表，至少包含所有 <= sqrt(n) 的素数
//   G_sum : g 的前缀和查询 G_sum(m)（可传 BS 块筛或 O(1) 函数）
//   f_pe  : 计算 f(p^e) mod mod，签名 (int p, int e) -> int
//   g_pe  : 计算 g(p^e) mod mod，签名 (int p, int e) -> int
// 注：依赖全局 mod；若 h(p^e) 有闭合公式，可直接替换 get_h 省去递推
template<class FuncG,class FuncF,class FuncGP>
int pn_sieve(int n,const vector<int> &pri,
             const FuncG &G_sum,const FuncF &f_pe,const FuncGP &g_pe){
    if(n<=0)return 0;
    int s=isqrt(n);
    int pcnt=(int)(upper_bound(pri.begin(),pri.end(),s)-pri.begin());
    vector<vector<int>> mp(pcnt);
    // 记忆化递推：h(p^e) = f(p^e) - sum_{i=1}^e g(p^i) * h(p^{e-i})
    auto get_h=[&](auto&& self,int pid,int e)->int{
        if(e==0)return 1;
        if(e==1)return 0; // 由 g(p)=f(p) 得 h(p)=0
        if((int)mp[pid].size()<=e)mp[pid].resize(e+1,-1);
        if(mp[pid][e]!=-1)return mp[pid][e];
        int p=pri[pid],res=f_pe(p,e)%mod;
        fu(i,1,e){
            int hi=self(self,pid,e-i);
            if(hi)res=(res-g_pe(p,i)%mod*hi%mod+mod)%mod;
        }
        return mp[pid][e]=(res+mod)%mod;
    };
    int ans=0;
    // DFS 枚举所有 Powerful Number d（每个素因子指数 >= 2）
    auto dfs=[&](auto&& self,int pid,int d,int hd)->void{
        int lim=n/d;
        ans=(ans+G_sum(lim)%mod*hd%mod)%mod;
        for(int i=pid;i<pcnt&&pri[i]<=lim/pri[i];i++){
            int p=pri[i],t=p*p;
            for(int e=2;;e++){
                int hpe=get_h(get_h,i,e);
                if(hpe)self(self,i+1,d*t,hd*hpe%mod);
                if(t>lim/p)break;
                t*=p;
            }
        }
    };
    dfs(dfs,0,1,1);
    return ans;
}
