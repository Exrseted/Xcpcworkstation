#pragma once
vector<int>g[N];
struct{int d,s;}ds[N];
int t=1,p[N<<1];
inline int high(int x){
    return 1<<__lg(x|1);
}
inline void build(int u,int f=0){
    p[ds[u].d=t]=u;
    t+=2;
    for(int v:g[u])if(v!=f)build(v,u);
    int x=t&-high(ds[u].d^t);
    ds[u].s=x;
    p[x]=f;
    if(!f)for(int i=1;i<t;i+=2){
        int v=p[i],y=ds[v].s;
        ds[v].s=ds[p[y]].s|(y&-y);
    }
}
inline int lca(int u,int v){
    if(u==v)return u;
    int du=ds[u].d,dv=ds[v].d;
    int su=ds[u].s,sv=ds[v].s;
    int z=su&sv&-(1<<__lg(du^dv));
    int m=(z&-z)-1;
    if(int k=su&m){
        int b=1<<__lg(k);
        u=p[(du|b)&-b];
    }
    if(int k=sv&m){
        int b=1<<__lg(k);
        v=p[(dv|b)&-b];
    }
    return ds[u].d<ds[v].d?u:v;
}
