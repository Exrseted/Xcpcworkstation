#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>
using namespace std;
using ll=long long;
#include "code.hpp"

int main(){
    // 1. 空树与单点查询、二次式拆直线模式（max(r^2 - (x-c)^2)）
    {
        LichaoDyn lc(1,100000000);
        assert(lc.query(5)==-LichaoDyn::INF);
        vector<pair<ll,ll>> circles={{10,5},{18,8},{30,3}};
        for(auto [c,r]:circles) lc.insert(2*c,r*r-c*c);
        for(ll x:{1LL,5LL,10LL,14LL,18LL,25LL,30LL,100000000LL}){
            ll best=-LichaoDyn::INF;
            for(auto [c,r]:circles) best=max(best,2*c*x+r*r-c*c);
            assert(lc.query(x)==best);
        }
    }

    // 2. 含负值域 [-1e9, 1e9] 的随机全局直线对拍
    mt19937_64 rng(20261216);
    for(int tc=0;tc<40;++tc){
        LichaoDyn lc(-1000000000LL,1000000000LL);
        vector<pair<ll,ll>> lines;
        for(int i=0;i<150;++i){
            ll k=(ll)(rng()%2000001)-1000000;
            ll b=(ll)(rng()%2000000001LL)-1000000000LL;
            lc.insert(k,b);
            lines.push_back({k,b});
            ll x=(ll)(rng()%2000000001LL)-1000000000LL;
            ll best=-LichaoDyn::INF;
            for(auto [lk,lb]:lines) best=max(best,lk*x+lb);
            assert(lc.query(x)==best);
        }
    }
    return 0;
}
