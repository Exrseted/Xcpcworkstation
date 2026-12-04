inline int isqrt(int x){
    if(x<=0)return 0;
    int s=sqrtl(x);
    while(s+1<=x/(s+1))s++;
    while(s>0&&s>x/s)s--;
    return s;
}
//块筛
struct BS{
    int n,s;
    vector<int> sm,lr;
    BS(int _=0):n(_),s(isqrt(_)){
        sm.assign(s+1,0);lr.assign(s+1,0);
    }
    int operator()(int x)const{
        if(x==0)return 0;
        return x<=s?sm[x]:lr[n/x];
    }
    //给定能 O(1)计算前缀和的函数 F(m),构造块筛
    template<class Func>
    static BS pref(int n,Func F){
        BS bs(n);
        fu(i,1,bs.s)bs.sm[i]=F(i);
        fu(i,1,bs.s)bs.lr[i]=F(n/i);
        return bs;
    }
    int get(int x)const{
        return sm[x]-sm[x-1];
    }
};
// 已知 F,G块筛求 H(h=f*g)的块筛
// 预处理前 n^(2/3)个 H_pre O(n^(2/3))
// 不预处理 O(n^(3/4))
BS bs_cov(const BS &F,const BS &G,
                    const vector<int>&H_pre={}){
    int n=F.n,s=F.s;
    int B=H_pre.empty()?0:(int)H_pre.size()-1;
    BS H(n);
    auto cal=[&](int m)->int {//单点求值
        if(m<=B)return H_pre[m];
        int a=isqrt(m);int res=0;
        fu(i,1,a)res+=F.get(i)*G(m/i);
        fu(i,1,a)res+=G.get(i)*F(m/i);
        return res-F(a)*G(a);
    };
    fu(i,1,s)H.sm[i]=cal(i);
    fd(i,s,1){
        int m=n/i;
        H.lr[i]=(m<=s)?H.sm[m]:cal(m);
    }
    return H;
}
//杜教筛 已知 H=f*g 的块筛、G的块筛（g(1)!=0），
//线性筛预处理的 F(1..B) 前缀和 F_pre[0..B]，
//反求 F的块筛
BS du_s(const BS &H,const BS &G,
                const vector<int> &F_pre){
    int n=H.n,s=H.s;
    if(n==0)return BS(0);
    int B=(int)F_pre.size()-1;
    BS F(n);
    fu(i,1,s)F.sm[i]=F_pre[i];
    auto get_F=[&](int x)->int {
         return x<=B?F_pre[x]:F.lr[n/x]; 
    };
    int G1=G.get(1);
    fd(k,s,1){
        int m=n/k;
        if(m<=B){
            F.lr[k]=F_pre[m];
            continue;
        }
        int a=isqrt(m);
        int s1=0,s2=0;
        fu(i,1,a)s1+=(F_pre[i]-F_pre[i-1])*G(m/i);
        fu(i,2,a)s2+=G.get(i)*get_F(m/i);
        F.lr[k]=(H(m)-s1-s2+F_pre[a]*G(a))/G1;
    }
    return F;
}