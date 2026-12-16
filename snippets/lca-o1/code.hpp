#pragma once
vector<int>g[N];
int t=1,d[N],s[N],p[N<<1];
int high(int x){
    return 1<<__lg(x|1);
}
void build(int u,int f){
    p[d[u]=t]=u;
    t+=2;
    for(int v:g[u]) if(v!=f) build(v,u);
    s[u]=t&-high(d[u]^t);
    p[s[u]]=f;
    if(!f) for(int i=1;i<t;i+=2){
        int v=p[i],x=s[v];
        s[v]=s[p[x]]|(x&-x);
    }
}
int lca(int u,int v){
    int z=s[u]&s[v]&-high(d[u]^d[v]);
    auto jump=[&](int x){
        int b=high(s[x]&((z&-z)-1));
        return p[(d[x]|b)&-b];
    };
    u=jump(u),v=jump(v);
    return d[u]<d[v]?u:v;
}
