#pragma once
inline vector<int> disc(const vector<int> &a){
    int n=a.size();
    vector<int> b(n);
    vector<int> idx(n);
    iota(idx.begin(),idx.end(),0);
    sort(idx.begin(),idx.end(),[&](int i,int j){ return a[i]<a[j]; });
    int k=-1;
    fu(t,0,n-1){
        if(t==0||a[idx[t]]!=a[idx[t-1]]) ++k;
        b[idx[t]]=k;         
    }
    return b;
}
