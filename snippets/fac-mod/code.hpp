#pragma once
inline int facmod_p(int n,int p){
    int res=1;
    vector<int> fac(p+5);
    fac[0]=1;
    fu(i,1,p-1)fac[i]=fac[i-1]*i%p;
    while(n>1){
        if((n/p)&1)res=p-res;
        res=res*fac[n%p]%p;
        n/=p;
    }
    return res;
}
inline int facmod_pa(int n,int p,int pa){
    int res=1;
    vector<int> fac(pa+5);
    fac[0]=1;
    fu(i,1,pa-1){//互质 
        fac[i]=i%p?fac[i-1]*i%pa:fac[i-1];
    }
    int fl=(p!=2)||(pa<=4);  //是原根 2,4,p^a,2*p^a
    while(n>1){
        if((n/pa)&fl)res=pa-res;
        res=res*fac[n%pa]%pa;
        n/=p;
    }
    return res;
}
