#pragma once
inline pair<int,int> sol2(int x){//Fn Fn+1
    if(x==0)return {0,1};
    auto [A,B]=sol2(x>>1);
    int a=A*(2*B%mod-A+mod)%mod;
    int b=(A*A%mod+B*B%mod)%mod;
    if(x&1) return {b,(a+b)%mod};//a b a+b
    else return {a,b};
}
