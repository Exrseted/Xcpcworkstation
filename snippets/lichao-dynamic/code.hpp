#pragma once
struct LichaoDyn{
    static constexpr ll INF=4e18;
    struct Line{
        ll k,b;
        ll eval(ll x)const{ return k*x+b;}
    };
    struct Nd{
        Line li;
        int ls,rs;
    };
    ll L,R;
    int rt=0;
    vector<Nd> tr;
    LichaoDyn(ll L,ll R):L(L),R(R),tr(1){}
    int ins(ll l,ll r,int u,Line cur){
        if(!u){
            tr.push_back({cur,0,0});
            return (int)tr.size()-1;
        }
        ll mid=(l+r)>>1;
        if(tr[u].li.eval(mid)<cur.eval(mid)) swap(tr[u].li,cur);
        if(l==r) return u;
        if(cur.eval(l)>tr[u].li.eval(l)){
            int ls=ins(l,mid,tr[u].ls,cur);
            tr[u].ls=ls;
        }
        else if(cur.eval(r)>tr[u].li.eval(r)){
            int rs=ins(mid+1,r,tr[u].rs,cur);
            tr[u].rs=rs;
        }
        return u;
    }
    ll qu(ll l,ll r,int u,ll x)const{
        if(!u) return -INF;
        ll mid=(l+r)>>1,tmp=tr[u].li.eval(x);
        if(l==r) return tmp;
        return max(tmp,x<=mid?qu(l,mid,tr[u].ls,x):qu(mid+1,r,tr[u].rs,x));
    }
    void insert(ll k,ll b){ rt=ins(L,R,rt,{k,b});}
    ll query(ll x)const{ return qu(L,R,rt,x);}
};
