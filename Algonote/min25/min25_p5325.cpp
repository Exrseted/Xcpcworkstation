// Luogu P5325 【模板】Min_25 筛
// f 积性，f(p^k) = p^k (p^k - 1)，求 sum_{i=1}^{n} f(i) mod 1e9+7，n <= 1e10
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007, INV2 = 500000004, INV6 = 166666668;

ll n, sq;
int cnt;                       // 质数个数
vector<ll> pr;                 // pr[1..cnt]：<= sqrt(n) 的质数，pr[0] = 1 方便写边界
vector<ll> sp1, sp2;           // sp1[j] = sum_{i<=j} p_i，sp2[j] = sum_{i<=j} p_i^2 (mod)
vector<ll> w;                  // 所有不同的 n / i，从大到小
vector<ll> g1, g2;             // g1[k] = sum_{p<=w[k]} p，g2[k] = sum_{p<=w[k]} p^2
vector<int> id1, id2;          // v<=sq: id1[v]；v>sq: id2[n/v]

int getid(ll v) { return v <= sq ? id1[v] : id2[n / v]; }

// S(x, j) = sum f(i)，2 <= i <= x，且 i 的最小质因子 > p_j
ll S(ll x, int j) {
    if (pr[j] >= x) return 0;
    int k = getid(x);
    // 质数部分：f(p) = p^2 - p，减去 <= p_j 的那些质数
    ll res = ((g2[k] - g1[k]) - (sp2[j] - sp1[j])) % MOD;
    // 合数部分：枚举最小质因子 p_i 和它的次数 e
    for (int i = j + 1; i <= cnt && pr[i] * pr[i] <= x; i++) {
        ll pe = pr[i];
        for (int e = 1; pe <= x; e++, pe *= pr[i]) {
            ll t = pe % MOD;
            ll fpe = t * ((t - 1 + MOD) % MOD) % MOD;      // f(p^e)
            res = (res + fpe * (S(x / pe, i) + (e > 1))) % MOD;
        }
    }
    return (res + MOD) % MOD;
}

int main() {
    scanf("%lld", &n);
    sq = sqrtl(n);
    while (sq * sq > n) sq--;
    while ((sq + 1) * (sq + 1) <= n) sq++;

    // 1. 线性筛出 <= sqrt(n) 的质数及前缀和
    vector<bool> np(sq + 2, false);
    pr.push_back(1); sp1.push_back(0); sp2.push_back(0);
    for (ll i = 2; i <= sq; i++) {
        if (!np[i]) {
            pr.push_back(i);
            sp1.push_back((sp1.back() + i) % MOD);
            sp2.push_back((sp2.back() + i * i) % MOD);
        }
        for (int j = 1; j < (int)pr.size() && i * pr[j] <= sq; j++) {
            np[i * pr[j]] = true;
            if (i % pr[j] == 0) break;
        }
    }
    cnt = pr.size() - 1;

    // 2. 整除分块取出所有关键点，并初始化 g(v) = sum_{2<=i<=v} i^s
    id1.assign(sq + 2, 0); id2.assign(sq + 2, 0);
    for (ll l = 1; l <= n; l = n / (n / l) + 1) {
        ll v = n / l;
        int k = w.size();
        w.push_back(v);
        (v <= sq ? id1[v] : id2[n / v]) = k;
        ll t = v % MOD;
        g1.push_back((t * (t + 1) % MOD * INV2 % MOD - 1 + MOD) % MOD);
        g2.push_back((t * (t + 1) % MOD * ((2 * t + 1) % MOD) % MOD * INV6 % MOD - 1 + MOD) % MOD);
    }

    // 3. 模拟埃氏筛：第 i 轮筛掉最小质因子恰为 p_i 的合数
    for (int i = 1; i <= cnt; i++) {
        ll p = pr[i];
        for (int k = 0; k < (int)w.size() && p * p <= w[k]; k++) {
            int t = getid(w[k] / p);
            g1[k] = (g1[k] - p * ((g1[t] - sp1[i - 1] + MOD) % MOD) % MOD + MOD) % MOD;
            g2[k] = (g2[k] - p * p % MOD * ((g2[t] - sp2[i - 1] + MOD) % MOD) % MOD + MOD) % MOD;
        }
    }

    // 4. 递归求答案，别忘了 f(1) = 1
    printf("%lld\n", (S(n, 0) + 1) % MOD);
    return 0;
}
