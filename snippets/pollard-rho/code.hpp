#pragma once
inline int pw(int a,int k,int mo){
    int ans=1;
    while(k){
        if(k&1)ans=(__int128)ans*a%mo;
        a=(__int128)a*a%mo;k>>=1;
    }
    return ans;
}
std::mt19937 gen(std::random_device{}());
inline int Miller_Rabin(int p){  
    if(p<2) return 0;
    if(p==2||p==3) return 1;
    if(!(p&1)) return 0;
    int d=p-1,r=0;
    while(!(d&1)) ++r,d>>=1;  
    fu(k,1,10){
        int a=(ll)gen()%(p-2)+2;
        int x=pw(a,d,p);
        if(x==1||x==p-1) continue;
        fu(i,0,r-2){
            x=(__int128)x*x%p;
            if (x==p-1) break;
        }
        if(x!=p-1) return 0;
    }
    return 1;
}
inline int Pollard_Rho(int x){
    int s=0,t=0;
    int c=(ll)gen()%(x-1)+1;
    int step=0,goal=1;
    int val=1;
    for(goal=1;;goal<<=1,s=t,val=1){  
        for(step=1;step<=goal;step++){
            t=((__int128)t*t%x+c)%x;
                val=(__int128)val*abs(t-s)%x;
            if(step%127==0){
                int d=gcd(val,x);
                if(d>1) return d;
            }
        }
        int d=__gcd(val,x);
        if(d>1) return d;
    }
}
vector<int> fac;
inline void get(int n){
    if(n==1) return;
    if(Miller_Rabin(n)){ 
        fac.push_back(n);
        return; 
    }
    int d=Pollard_Rho(n);
    while(d>=n) d=Pollard_Rho(n);
    get(d);get(n/d);
}
//转换为 [v,vp] 的形式
//注意 n != 1
sort(fac.begin(),fac.end());
vector<pii> cnt;
for(int i=0,j;i<(int)fac.size();i=j){
    for(j=i;j<(int)fac.size()&&fac[j]==fac[i];j++);
        cnt.push_back({fac[i],j-i});
}
