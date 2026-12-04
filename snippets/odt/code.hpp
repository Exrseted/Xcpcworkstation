#pragma once
struct nd{
    int l,r;
    mutable int v;
    nd(int l=0,int r=-1,int v=0):l(l),r(r),v(v){}
    bool operator<(const nd &p) const{
        return l<p.l;
    }
};
set<nd> odt;
inline auto split(int pos){
    auto it=odt.lower_bound(nd(pos));
    if(it!=odt.end()&&it->l==pos)return it;
    --it;
    int l=it->l,r=it->r,v=it->v;
    odt.erase(it);odt.insert(nd(l,pos-1,v));
    return odt.insert(nd(pos,r,v)).first;
}
inline void assign(int l,int r,int v){//区间推平
    auto itr=split(r+1);
    auto itl=split(l);
    odt.erase(itl,itr);
    odt.insert(nd(l,r,v));
}
inline int sum(int l,int r){
    auto itr=split(r+1);
    auto itl=split(l);
    int tmp=0;
    for(auto it=itl;it!=itr;++it){
        tmp+=it->v;
    }
    return tmp;
}
signed main(){
    int n=read();
    odt.insert(nd(1,n,0));
    odt.insert(nd(n+1,n+1,0));
    return 0;
}
