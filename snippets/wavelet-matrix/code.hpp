#pragma once
struct Bitvec{
    vector<uint64_t> b;
    vector<int> s;
    Bitvec(int n=0):b((n>>6)+1),s((n>>6)+1){}
    void set(int i){
        b[i>>6]|=1ull<<(i&63);
    }
    int count(uint64_t x)const{
        return __builtin_popcountll(x);
    }
    void build(){
        fu(i,1,b.size()-1)
            s[i]=s[i-1]+count(b[i-1]);
    }
    int rank1(int p)const{ // [0, p) 中 1 的个数
        return s[p>>6]+count(b[p>>6]&((1ull<<(p&63))-1));
    }
    int rank0(int p)const{
        return p-rank1(p);
    }
};
struct Wavelet{
    int n,lg;
    bool fl;
    vector<int> v,z;
    vector<Bitvec> bv;
    // fl=1自动离散化(支持负数/大值域,不可用max_xor)
    // fl=0原值建表(要求b[i]>=0，支持max_xor)
    Wavelet(const vector<int>& b,bool fl=1):
            n(b.size()),fl(fl){
        vector<int> a=b;
        if(fl){
            v=b;
            sort(v.begin(),v.end());
            v.erase(unique(v.begin(),v.end()),v.end());
            int m=v.size();
            lg=1;
            while((1<<lg)<m) ++lg;
            fu(i,0,n-1)
                a[i]=lower_bound(v.begin(),v.end(),b[i])-v.begin();
        }
        else{
            int mx=a.empty()?0:*max_element(a.begin(),a.end());
            lg=1;
            while((1LL<<lg)<=mx) ++lg;
        }
        bv.assign(lg,Bitvec(n));
        z.assign(lg,0);
        fd(d,lg-1,0){
            fu(i,0,n-1)
                if((a[i]>>d)&1) bv[d].set(i);
            bv[d].build();
            auto m=stable_partition(a.begin(),a.end(),[&](int x){
                return !((x>>d)&1);
            });
            z[d]=m-a.begin();
        }
    }
    //[l,r) 第k小 0-idx
    int kth(int l,int r,int k)const{
        int id=0;
        fd(d,lg-1,0){
            int l0=bv[d].rank0(l),r0=bv[d].rank0(r);
            int c0=r0-l0;
            if(k<c0){
                l=l0,r=r0;
            }
            else{
                k-=c0;
                id|=1<<d;
                l=z[d]+l-l0,r=z[d]+r-r0;
            }
        }
        return fl?v[id]:id;
    }
    int count_id(int l,int r,ll u)const{
        if(u<=0)return 0;
        if(u>=(fl?(ll)v.size():(1ll<<lg)))
            return r-l;
        int ans=0;
        fd(d,lg-1,0){
            int l0=bv[d].rank0(l),r0=bv[d].rank0(r);
            if(((u>>d)&1)^1){
                l=l0,r=r0;
            }
            else{
                ans+=r0-l0;
                l=z[d]+l-l0,r=z[d]+r-r0;
            }
        }
        return ans;
    }
    //[l,r)严格小于u的元素个数
    int count_lt(int l,int r,int u)const{
        return count_id(l,r,fl?
            (ll)(lower_bound(v.begin(),v.end(),u)-v.begin()):(ll)u
        );
    }
    //[l,r)小于等于val的元素个数
    int count_le(int l,int r,int u)const{
        return count_id(l,r,fl?
            (ll)(upper_bound(v.begin(),v.end(),u)-v.begin()):(ll)u+1
        );
    }
    //[l,r)与x异或最大值 需fl=0且l<r
    int max_xor(int l,int r,int x)const{
        int ans=0;
        fd(d,lg-1,0){
            int l0=bv[d].rank0(l),r0=bv[d].rank0(r);
            int c0=r0-l0,c1=r-l-c0;
            if(((x>>d)&1)?(c0>0):(c1==0)){
                l=l0,r=r0;
            }
            else{
                ans|=1<<d;
                l=z[d]+l-l0,r=z[d]+r-r0;
            }
        }
        return ans^x;
    }
};
