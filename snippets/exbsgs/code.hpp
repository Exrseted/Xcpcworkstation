#pragma once
inline int pw(int a,int k,int mod){
    int ans=1;
    while(k){
        if(k&1)ans=ans*a%mod;
        a=a*a%mod;
        k>>=1;
    }
    return ans;
}
inline void exgcd(int a,int b,int &x,int &y){//|x| \le a,|y| \le b
    if(!b){
        x=1;y=0;return;
    }
    exgcd(b,a%b,x,y);
    int t=x;
    x=y;y=t-a/b*y;
}
inline int inv(int a,int n){
    int x,y;
    exgcd(a,n,x,y);
    return (x+n)%n;
}
inline int BSGS(int b,int n,int mod){//普通的BSGS b与mod互质
    b%=mod,n%=mod;
    if(n==1) return 0;
    if(b==0) return (n==0)?1:-1000;
    unordered_map<int,int> mp;
    int T=ceil(sqrt(mod))+1;
    int iv=inv(b,mod),tmp=1;
    fu(i,0,T){
        if(!mp.count(tmp*n%mod))mp[tmp*n%mod]=i;
        tmp=tmp*iv%mod;
    }
    tmp=1;
    int t=pw(b,T,mod);
    fu(i,0,T){
        if(mp.count(tmp))
            return i*T+mp[tmp];
        tmp=tmp*t%mod;
    }
    return -1000;
}
inline int sol(int b,int n,int mod){
    if(n==1||mod==1) return 0;
    int d=__gcd(b,mod);
    if(d==1)return BSGS(b,n,mod);
    if(n%d)return -1000;
    mod/=d;
    return sol(b%mod,(n/d)*inv(b/d,mod)%mod,mod)+1;
}
inline int mlog(int b,int n,int mod){
    //find x, b^x = n  (% mod)
    if(mod==1) return 0; 
    b%=mod;n%=mod;
    if(n==1)return 0;
    if(b==0)return (n==0)?1:-1000;
    return sol(b,n,mod); 
}
