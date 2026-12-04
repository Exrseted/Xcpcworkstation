#pragma once
#include "geo-vec/code.hpp"
#include "geo-cmp/code.hpp"
// 返回合并后的凸包 M(0-index, 首尾闭合)
inline vector<vec> Merge(const vector<vec> &A,
                            const vector<vec> &B){
    int n=(int)A.size()-1,m=(int)B.size()-1;
    if(n<=0){
        vector<vec> res=B;
        for(auto &p:res) p=p+A[0];
        return res;
    }
    if(m<=0){
        vector<vec> res=A;
        for(auto &p:res) p=p+B[0];
        return res;
    }
    vector<vec> e1,e2;
    fu(i,0,n-1) e1.push_back(A[i+1]-A[i]);
    fu(i,0,m-1) e2.push_back(B[i+1]-B[i]);
    vector<vec> e(n+m);
    merge(e1.begin(),e1.end(),e2.begin(),
                e2.end(),e.begin(),cmp1);
    vector<vec> M;
    vec st=A[0]+B[0];
    M.push_back(st);
    for (auto v:e){
        st=st+v;
        while(M.size()>=2){
            vec lst=M.back()-M[M.size()-2];
            if (lst*v==0&&(lst&v)>0){
                M.pop_back();
            } else break;
        }
        M.push_back(st);
    }
    return M;
}
