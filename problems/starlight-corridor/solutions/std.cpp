#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

using namespace std;

#define int long long
using ll = long long;
using db = long double;
using i128 = __int128;
#define fu(a, b, c) for (int a = (b); a <= (c); ++a)
#define fd(a, b, c) for (int a = (b); a >= (c); --a)

struct FastInput {
    static constexpr size_t BUF_SIZE = 1 << 20;
    char buf[BUF_SIZE];
    size_t idx = 0, len = 0;

    inline char next_char() {
        if (idx >= len) {
            len = fread(buf, 1, BUF_SIZE, stdin);
            idx = 0;
            if (len == 0) return 0;
        }
        return buf[idx++];
    }

    template <typename T>
    inline bool read_int(T& out) {
        char c = next_char();
        while (c && c <= ' ') c = next_char();
        if (!c) return false;
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = next_char();
        }
        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = next_char();
        }
        out = neg ? -val : val;
        return true;
    }
} fin;

struct vec {
    int x, y;
    vec(int _ = 0, int __ = 0) : x(_), y(__) {}
    inline vec operator-(const vec& other) const {
        return {x - other.x, y - other.y};
    }
    inline vec operator+(const vec& other) const {
        return {x + other.x, y + other.y};
    }
    inline i128 operator*(const vec& other) const {
        return (i128)x * other.y - (i128)y * other.x;
    }
    inline bool operator==(const vec& other) const {
        return x == other.x && y == other.y;
    }
    inline i128 len2() const {
        return (i128)x * x + (i128)y * y;
    }
};

inline bool cmp(const vec& a, const vec& b) {
    if (a.x == b.x) return a.y < b.y;
    return a.x < b.x;
}

inline vector<vec> hull(vector<vec>& p) {
    // 传入 1-index，输出 0-index 且首尾闭合
    sort(p.begin() + 1, p.end(), cmp);
    p.erase(unique(p.begin() + 1, p.end()), p.end());

    int n = (int)p.size() - 1;
    if (n <= 1) {
        return n == 1 ? vector<vec>{p[1]} : vector<vec>{};
    }

    int top = 0;
    vector<int> vis(n + 1, 0), stk(n + 5, 0);
    stk[++top] = 1;
    fu(i, 2, n) {
        while (top >= 2 && ((p[stk[top]] - p[stk[top - 1]]) * (p[i] - p[stk[top]])) <= 0) {
            vis[stk[top--]] = 0;
        }
        vis[i] = 1;
        stk[++top] = i;
    }
    int tmp = top;
    fd(i, n - 1, 1) {
        if (vis[i]) continue;
        while (top > tmp && ((p[stk[top]] - p[stk[top - 1]]) * (p[i] - p[stk[top]])) <= 0) {
            vis[stk[top--]] = 0;
        }
        vis[i] = 1;
        stk[++top] = i;
    }

    vector<vec> as;
    as.reserve(top);
    fu(i, 1, top) as.push_back(p[stk[i]]);
    return as;
}

signed main() {
    int T;
    if (!fin.read_int(T)) return 0;

    const db TWO_PI = 2.0L * acosl(-1.0L);
    while (T--) {
        int n;
        fin.read_int(n);
        vector<vec> p(2 * n + 1);
        fu(i, 1, n) {
            fin.read_int(p[i].x);
            fin.read_int(p[i].y);
            p[n + i] = {-p[i].x, -p[i].y};
        }

        vector<vec> hp = hull(p);
        db L = 0.0L;
        int m = (int)hp.size();
        fu(i, 1, m - 1) {
            L += sqrtl((db)(hp[i] - hp[i - 1]).len2());
        }
        printf("%.13Lf\n", L / TWO_PI);
    }
    return 0;
}
