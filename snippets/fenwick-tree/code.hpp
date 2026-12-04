#pragma once
struct BIT{
    int n;
    vector<int> tr;
    BIT(int n): n(n),tr(n+1){}
    inline void add(int x,int c){
        for(;x<=n;x+=x&-x)tr[x]+=c;
    }
    inline int qu(int x){
        int sum=0;
        for(;x;x-=x&-x)sum+=tr[x];
        return sum;
    }
    inline int query(int l,int r){
        if(l>r) return 0;
        return qu(r)-qu(l-1);
    }
    inline void clear(){
        fill(tr.begin(),tr.end(),0);
    }
    inline int kth(int k){//前缀和>=k的最小位置
        int idx=0;
        for(int i=1<<__lg(n);i>0;i>>=1){
            if(idx+i<=n&&tr[idx+i]<k){
                idx+=i;
                k-=tr[idx];
            }
        }
        return idx+1; //找不到时返回 n+1
    }
};
