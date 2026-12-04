#pragma once
vector<int> pri;
signed main(){
    phi[1]=1;
    fu(i,2,n){
        if(!vis[i])pri.push_back(i),phi[i]=i-1;
        for(auto p:pri){
            if(p*i>n)break;
            vis[p*i]=1;
            if(i%p==0){
                phi[p*i]=phi[i]*p;//phi(p^k)=(p-1)p^(k-1)
                break;  
            }
            phi[p*i]=phi[p]*phi[i];
        }
    }
    return 0;
}
