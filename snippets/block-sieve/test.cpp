#include <bits/stdc++.h>
#include <cassert>
using namespace std;
#define int long long
#define fu(i, l, r) for (int i = (l); i <= (r); ++i)
#define fd(i, r, l) for (int i = (r); i >= (l); --i)

#include "code.hpp"

static vector<int> brute_conv(const vector<int>& f, const vector<int>& g, int n) {
    vector<int> h(n + 1, 0);
    fu(i, 1, n) {
        for (int j = 1; i * j <= n; ++j) {
            h[i * j] += f[i] * g[j];
        }
    }
    return h;
}

static vector<int> pref_sum(const vector<int>& a) {
    vector<int> s(a.size(), 0);
    for (int i = 1; i < (int)a.size(); ++i) s[i] = s[i - 1] + a[i];
    return s;
}

static BS from_vec(const vector<int>& s, int n) {
    return BS::pref(n, [&](int m) { return s[m]; });
}

static void check_bs(const BS& bs, const vector<int>& s, int n) {
    assert(bs(0) == 0);
    fu(i, 1, bs.s) {
        assert(bs(i) == s[i]);
        assert(bs.get(i) == s[i] - s[i - 1]);
    }
    fu(k, 1, bs.s) {
        int m = n / k;
        assert(bs(m) == s[m]);
    }
}

signed main() {
    // 1. isqrt tests including edge cases and near LLONG_MAX
    assert(isqrt(-5) == 0);
    assert(isqrt(0) == 0);
    assert(isqrt(1) == 1);
    assert(isqrt(2) == 1);
    assert(isqrt(3) == 1);
    assert(isqrt(4) == 2);
    assert(isqrt(8) == 2);
    assert(isqrt(9) == 3);
    assert(isqrt(1000000000000000000LL) == 1000000000LL);
    assert(isqrt(999999999999999999LL) == 999999999LL);
    int mx = 3037000499LL;
    assert(isqrt(mx * mx) == mx);
    assert(isqrt(mx * mx - 1) == mx - 1);
    assert(isqrt(LLONG_MAX) == mx);

    // 2. Small n exhaustive tests (including n = 0..80) for bs_cov & du_s
    mt19937_64 rng(42);
    fu(n, 0, 80) {
        vector<int> f(n + 1, 0), g(n + 1, 0);
        fu(i, 1, n) {
            f[i] = (int)(rng() % 21) - 10;
            g[i] = (i == 1 ? 3 : (int)(rng() % 21) - 10); // g(1) != 1
        }
        auto h = brute_conv(f, g, n);
        auto Fp = pref_sum(f), Gp = pref_sum(g), Hp = pref_sum(h);
        auto F = from_vec(Fp, n), G = from_vec(Gp, n), H = from_vec(Hp, n);

        // bs_cov without precomp
        check_bs(bs_cov(F, G), Hp, n);
        // bs_cov with partial and full precomp
        for (int B : {0LL, min(n, 3LL), n}) {
            vector<int> H_pre(Hp.begin(), Hp.begin() + B + 1);
            check_bs(bs_cov(F, G, H_pre), Hp, n);
        }

        // du_s without precomp, partial precomp (B < sqrt(n)), and full precomp
        check_bs(du_s(H, G), Fp, n);
        for (int B : {0LL, min(n, 2LL), min(n, isqrt(n)), n}) {
            vector<int> F_pre(Fp.begin(), Fp.begin() + B + 1);
            check_bs(du_s(H, G, F_pre), Fp, n);
        }
    }

    // 3. Classical number-theoretic functions: mu and phi up to n = 5000
    {
        int n = 5000;
        vector<int> mu(n + 1, 0), phi(n + 1, 0);
        mu[1] = 1;
        phi[1] = 1;
        fu(i, 1, n) {
            for (int j = 2 * i; j <= n; j += i) {
                mu[j] -= mu[i];
            }
            phi[i] = i;
        }
        fu(i, 2, n) if (phi[i] == i) {
            for (int j = i; j <= n; j += i) phi[j] -= phi[j] / i;
        }
        auto mu_p = pref_sum(mu), phi_p = pref_sum(phi);

        auto One = BS::pref(n, [](int m) { return m; });
        auto Eps = BS::pref(n, [](int m) { return m >= 1 ? 1LL : 0LL; });
        auto Id = BS::pref(n, [](int m) { return m * (m + 1) / 2; });

        // mu * 1 = eps
        int B = 300;
        vector<int> mu_pre(mu_p.begin(), mu_p.begin() + B + 1);
        check_bs(du_s(Eps, One, mu_pre), mu_p, n);
        check_bs(du_s(Eps, One), mu_p, n);

        // phi * 1 = id
        vector<int> phi_pre(phi_p.begin(), phi_p.begin() + B + 1);
        check_bs(du_s(Id, One, phi_pre), phi_p, n);
        check_bs(du_s(Id, One), phi_p, n);

        // phi = mu * id via bs_cov
        auto Mu = du_s(Eps, One, mu_pre);
        check_bs(bs_cov(Mu, Id), phi_p, n);
        check_bs(bs_cov(Mu, Id, phi_pre), phi_p, n);
    }
    return 0;
}
