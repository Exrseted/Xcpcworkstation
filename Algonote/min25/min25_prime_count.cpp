// Min_25 第一部分单独使用：求 pi(n)（n 以内质数个数），n <= 1e11 级别
// 这是理解 Min_25 的最小例子：只有 "模拟埃氏筛" 这一步
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ll n;
    scanf("%lld", &n);
    ll sq = sqrtl(n);
    while (sq * sq > n) sq--;
    while ((sq + 1) * (sq + 1) <= n) sq++;

    vector<ll> w, g;                       // w: 所有 n/i（降序）；g[k]: 当前 "幸存者" 个数
    vector<int> id1(sq + 2), id2(sq + 2);
    for (ll l = 1; l <= n; l = n / (n / l) + 1) {
        ll v = n / l;
        (v <= sq ? id1[v] : id2[n / v]) = w.size();
        w.push_back(v);
        g.push_back(v - 1);                // 一开始 2..v 全部幸存
    }
    auto getid = [&](ll v) { return v <= sq ? id1[v] : id2[n / v]; };

    int j = 0;                             // 已处理的质数个数（= 比当前 p 小的质数个数）
    for (ll p = 2; p <= sq; p++) {
        // p 是质数 <=> 在 p-1 轮之后 p 仍幸存 <=> pi(p) != pi(p-1)
        if (g[getid(p)] == g[getid(p - 1)]) continue;
        for (int k = 0; k < (int)w.size() && p * p <= w[k]; k++)
            g[k] -= g[getid(w[k] / p)] - j;   // 删去 p * m，m 幸存且 m >= p
        j++;
    }
    printf("%lld\n", g[0]);
    return 0;
}
