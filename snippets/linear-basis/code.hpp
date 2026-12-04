#pragma once
struct Lb{
    int bit;
    vector<int> p,d;
    int tot,cnt;//tot: 总插入数 cnt: 有效数（秩）
    Lb(int n=52): bit(n),p(n+1,0),tot(0),cnt(0){}
    inline void ins(int x){
        tot++;
        fd(i,bit,0){
            if((x>>i)&1){
                if(!p[i]){
                    p[i]=x; cnt++; break;
                }
                x^=p[i];
            }
        }
    }
    inline int qmx() const{
        int res=0;
        fd(i,bit,0)
            res=max(res,res^p[i]);
        return res;
    }
    inline int qmn() const{
        fu(i,0,bit){
            if(p[i]){
                return p[i];
            }
        }
        return 0;
    }
    inline int ck(int x) const{
        fd(i,bit,0){
            if((x>>i)&1){
                if(!p[i]) return 0;
                x^=p[i];
            }
        }
        return x==0;
    }
    inline void merge(const Lb &other){
        for(auto v: other.p){
            if(v) ins(v);
        }
        tot+=other.tot-other.cnt;
    }
    //求 k-th 前必须 rebuild
    inline void rebuild(){
        d.clear();
        fd(i,bit,0)fd(j,i-1,0){
            if((p[i]>>j)&1)p[i]^=p[j];
        }
        fu(i,0,bit){
            if(p[i]) d.push_back(p[i]);
        }
    }
    inline int kmn(int k){
        if(k<=0)return -1;
        if(tot>cnt) k--;
        if(k>=(1ll<<d.size())) return -1;
        if(k==0) return 0;
        int res=0;
        fu(i,0,(int)d.size()-1){
            if ((k>>i)&1) res^=d[i];
        }
        return res;
    }
    inline int kmx(int k){
        int sum=(1ll<<d.size())-1+(tot>cnt);
        if(k>sum) return -1;
        return kmn(sum-k+1);
    }
};
