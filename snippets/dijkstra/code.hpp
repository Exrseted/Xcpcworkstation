#pragma once
int n,m,dis[N],s;
struct nd{
    int y,z;
};
vector<nd> g[N];
priority_queue<pii>q;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    n=read();m=read();s=read();
    fu(i,1,m){
        int x,y,z;
        x=read();y=read();z=read();
        g[x].push_back({y,z});
    }
    fu(i,1,n)
        if(i!=s)dis[i]=inf;
    vector<int>vis(n+1);
    q.push({0,s});
    while(!q.empty()){
        auto tmp=q.top();
        q.pop();
        int x=tmp.second;
        if(vis[x])continue;
        vis[x]=1;
        for(auto [y,z]:g[x]){
            if(dis[x]+z<dis[y]){
                dis[y]=dis[x]+z;
                if(!vis[y])q.push({-dis[y],y});
            }
        }
    }
    return 0;
}
