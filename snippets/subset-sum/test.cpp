#include <algorithm>
#include <bitset>
#include <cassert>
#include <initializer_list>
#include <random>
#include <vector>
using namespace std;
#define fu(a,b,c) for(int a=b;a<=c;a++)
const int inf=1e9;
#include "code.hpp"

vector<int> brute_dp(const vector<int>&a,int n){
    int s=0;
    fu(i,1,n)s+=a[i];
    vector<int>dp(s+1,inf);
    dp[0]=0;
    fu(i,1,n){
        for(int x=a[i];x<=s;x++){
            if(dp[x]==inf&&dp[x-a[i]]<i)dp[x]=i;
        }
    }
    return dp;
}

void check_case(const vector<int>&vals,bool verify_reconstruct=true){
    int n=(int)vals.size();
    vector<int>a(n+1,0);
    int s=0;
    fu(i,1,n)a[i]=vals[i-1],s+=a[i];
    vector<int>got=subset_sum(a,n);
    vector<int>exp=brute_dp(a,n);
    assert(got==exp);
    if(verify_reconstruct){
        for(int c=0;c<=s;c++){
            if(got[c]==inf)continue;
            int sum=0,prev=n+1;
            for(int x=c;x>0;){
                int idx=got[x];
                assert(idx>=1&&idx<prev);
                prev=idx;
                sum+=a[idx];
                x-=a[idx];
            }
            assert(sum==c);
        }
    }
}

int main(){
    mt19937 rng(20261223);

    // 1. 边界用例
    check_case({});
    check_case({1});
    check_case({7});
    check_case({1,1});
    check_case({3,5});
    check_case({5,3});
    check_case({1,2,4,8,16});
    check_case({1,1,2,3,5,8,13,21});
    check_case(vector<int>(50,1));
    check_case(vector<int>(20,7));
    check_case({10,20,30,15,25,35});
    check_case({100,1,1,1,100,2,3});

    // 2. 随机小规模全 dp 数组与方案还原对拍
    for(int t=0;t<300;t++){
        int n=uniform_int_distribution<int>(1,30)(rng);
        int mx=(t%3==0)?5:(t%3==1)?20:100;
        vector<int>vals(n);
        for(int i=0;i<n;i++)vals[i]=uniform_int_distribution<int>(1,mx)(rng);
        check_case(vals,true);
    }

    // 3. 较大规模与 bitset 对拍（混合重复小值与随机大值）
    {
        const int MAXS=200000;
        vector<int>a(1,0);
        int s=0;
        while(s<MAXS){
            int lim=min(MAXS-s,uniform_int_distribution<int>(1,3)(rng)==1?5:500);
            int x=uniform_int_distribution<int>(1,lim)(rng);
            a.push_back(x);
            s+=x;
        }
        int n=(int)a.size()-1;
        vector<int>dp=subset_sum(a,n);
        bitset<MAXS+1>bs;
        bs[0]=1;
        fu(i,1,n)bs|=(bs<<a[i]);
        fu(x,0,s)assert((dp[x]!=inf)==bs[x]);
    }

    // 4. 大量相同元素与大素数交替
    {
        const int MAXS=100000;
        vector<int>a(1,0);
        int s=0;
        for(int i=0;i<30000&&s+2<=MAXS;i++)a.push_back(2),s+=2;
        for(int p:{97,101,103,107,109,1009,10007}){
            if(s+p<=MAXS)a.push_back(p),s+=p;
        }
        int n=(int)a.size()-1;
        vector<int>dp=subset_sum(a,n);
        bitset<MAXS+1>bs;
        bs[0]=1;
        fu(i,1,n)bs|=(bs<<a[i]);
        fu(x,0,s)assert((dp[x]!=inf)==bs[x]);
    }

    return 0;
}
