#pragma once
struct RMQ{
    vector<int> a,t[32];
    vector<unsigned> s;
    int qu(int l,int r) const{
        if(r-l<32) return a[l+__builtin_clz(s[r]<<(31-r+l))];
        int x=l/16+1,y=r/16,k=__lg(y-x);
        return max({qu(l,l+31),qu(r-31,r),t[k][x],t[k][y-(1<<k)]});
        //求最小值这个和下面while 同时改
    }
    RMQ(vector<int> v):a(move(v)),s(a.size()){
        unsigned x=0;
        fu(i,0,(int)a.size()-1){
            while(x&&a[i-1-__builtin_ctz(x)]<=a[i])
                x&=x-1;
            s[i]=x=x<<1|1;
            if(i%16==15) for(int k=0;(16LL<<k)<=i+1;++k)
                t[k].push_back(qu(i+1-(16<<k),i));
        }
    }
};
