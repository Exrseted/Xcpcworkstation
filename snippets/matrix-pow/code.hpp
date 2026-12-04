#pragma once
struct mat{
    int a[sz][sz];
    mat(){
        memset(a,0,sizeof(a));
    } 
    mat operator*(const mat &other)const{
        mat ans;
        fu(i,0,sz-1)
            fu(k,0,sz-1){
                if(a[i][k]==0)continue;
                fu(j,0,sz-1)
                    ans.a[i][j]=(ans.a[i][j]+
                    a[i][k]*other.a[k][j]%mod)%mod;
            }
        return ans;
    }
};
inline mat pw(mat M,int k){
    mat res;
    fu(i,0,sz-1)res.a[i][i]=1;
    while(k){
        if(k&1)res=res*M;
        M=M*M;
        k>>=1;
    }
    return res;
}
