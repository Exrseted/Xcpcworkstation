#include <algorithm>
#include <cassert>
#include <functional>
#include <random>
#include <utility>
#include <vector>
using namespace std;
#ifndef __GLIBCXX__
inline int __lg(int x){return 31-__builtin_clz(x);}
inline long long __lg(long long x){return 63-__builtin_clzll(x);}
#endif
const int N=50005;
#include "code.hpp"

struct BruteLCA{
    int n,lg;
    vector<int> dep;
    vector<vector<int>> up;
    BruteLCA(int n,int rt,const vector<vector<int>>& adj):n(n),lg(__lg(max(n,1))+1),dep(n+1),up(lg,vector<int>(n+1)){
        function<void(int,int)> dfs=[&](int u,int f){
            up[0][u]=f;
            dep[u]=dep[f]+1;
            for(int k=1;k<lg;k++) up[k][u]=up[k-1][up[k-1][u]];
            for(int v:adj[u]) if(v!=f) dfs(v,u);
        };
        dfs(rt,0);
    }
    int query(int u,int v)const{
        if(dep[u]<dep[v]) swap(u,v);
        int diff=dep[u]-dep[v];
        for(int k=0;k<lg;k++) if((diff>>k)&1) u=up[k][u];
        if(u==v) return u;
        for(int k=lg-1;k>=0;k--) if(up[k][u]!=up[k][v]) u=up[k][u],v=up[k][v];
        return up[0][u];
    }
};

void run_tree(int n,int rt,const vector<pair<int,int>>& edges,int qcnt,mt19937& rng){
    t=1;
    ds[0]={0,0};
    vector<vector<int>> adj(n+1);
    for(int i=1;i<=n;i++) g[i].clear();
    for(auto [u,v]:edges){
        g[u].push_back(v);
        g[v].push_back(u);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    build(rt);
    BruteLCA brute(n,rt,adj);
    if(n<=80){
        for(int u=1;u<=n;u++){
            for(int v=1;v<=n;v++){
                assert(lca(u,v)==brute.query(u,v));
            }
        }
    }else{
        for(int u=1;u<=n;u++){
            assert(lca(u,u)==u);
            assert(lca(u,rt)==rt);
            assert(lca(rt,u)==rt);
        }
        uniform_int_distribution<int> dist(1,n);
        for(int i=0;i<qcnt;i++){
            int u=dist(rng),v=dist(rng);
            assert(lca(u,v)==brute.query(u,v));
        }
    }
}

int main(){
    mt19937 rng(20261216);

    // 1. 单节点与双节点边界
    run_tree(1,1,{},10,rng);
    run_tree(2,1,{{1,2}},10,rng);
    run_tree(2,2,{{1,2}},10,rng);

    // 2. 链、菊花图、完全二叉树（全点对穷举）
    {
        int n=64;
        vector<pair<int,int>> chain,star,bin;
        for(int i=2;i<=n;i++){
            chain.push_back({i-1,i});
            star.push_back({1,i});
            bin.push_back({i/2,i});
        }
        run_tree(n,1,chain,0,rng);
        run_tree(n,37,chain,0,rng);
        run_tree(n,1,star,0,rng);
        run_tree(n,17,star,0,rng);
        run_tree(n,1,bin,0,rng);
        run_tree(n,29,bin,0,rng);
    }

    // 3. 多组不同规模随机树（含 2^k 及 2^k+-1 节点数边界）
    for(int n:{3,4,7,8,9,15,16,17,31,32,33,63,64,65}){
        for(int rep=0;rep<5;rep++){
            vector<pair<int,int>> edges;
            for(int i=2;i<=n;i++){
                int f=uniform_int_distribution<int>(1,i-1)(rng);
                edges.push_back({f,i});
            }
            int rt=uniform_int_distribution<int>(1,n)(rng);
            run_tree(n,rt,edges,0,rng);
        }
    }

    // 4. 较大规模随机树 + 随机长链混合
    {
        int n=30000;
        vector<pair<int,int>> edges;
        for(int i=2;i<=n;i++){
            int f=(i<=10000)?(i-1):uniform_int_distribution<int>(max(1,i-500),i-1)(rng);
            edges.push_back({f,i});
        }
        run_tree(n,12345,edges,50000,rng);
    }

    return 0;
}
