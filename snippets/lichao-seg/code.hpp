#pragma once
struct Lichao{
    static constexpr db eps=1e-9;
    struct Line{
        db k,b;int id;
        db eval(int x)const{ return k*x+b;}
    };
    int n,tot=0;
    vector<Line> tr;
    Lichao(int n):n(n),tr(4*n+5,{0,0,0}){}
    static bool better(const Line& a,const Line& b,int x){
        if(!b.id) return 1;
        if(!a.id) return 0;
        db va=a.eval(x),vb=b.eval(x);
        if(fabs(va-vb)>eps) return va>vb;
        return a.id<b.id;
    }
    void add(int u,int l,int r,Line v){
        int mid=(l+r)>>1;
        if(better(v,tr[u],mid)) swap(v,tr[u]);
        if(l==r||!v.id) return;
        if(better(v,tr[u],l)) add(u<<1,l,mid,v);
        else if(better(v,tr[u],r)) add(u<<1|1,mid+1,r,v);
    }
    void ins(int u,int l,int r,int ql,int qr,Line v){
        if(ql<=l&&r<=qr) return add(u,l,r,v);
        int mid=(l+r)>>1;
        if(ql<=mid) ins(u<<1,l,mid,ql,qr,v);
        if(qr>mid) ins(u<<1|1,mid+1,r,ql,qr,v);
    }
    Line qry(int u,int l,int r,int x)const{
        if(l==r) return tr[u];
        int mid=(l+r)>>1;
        Line res=x<=mid?qry(u<<1,l,mid,x):qry(u<<1|1,mid+1,r,x);
        return better(tr[u],res,x)?tr[u]:res;
    }
    void insert(int x0,int y0,int x1,int y1){
        if(x0>x1) swap(x0,x1),swap(y0,y1);
        Line v;
        if(x0==x1) v={0,(db)max(y0,y1),++tot};
        else{
            db k=(db)(y1-y0)/(x1-x0);
            v={k,y0-k*x0,++tot};
        }
        ins(1,1,n,x0,x1,v);
    }
    int query(int x)const{ return qry(1,1,n,x).id;}
};
