#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

using namespace std;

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
    bool read_int(T& out) {
        char c = next_char();
        while (c && (c <= ' ')) c = next_char();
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

struct Point {
    long long x, y;
    bool operator<(const Point& o) const {
        return x < o.x || (x == o.x && y < o.y);
    }
    bool operator==(const Point& o) const {
        return x == o.x && y == o.y;
    }
};

static inline __int128 cross(const Point& a, const Point& b, const Point& c) {
    return (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x);
}

int main() {
    int T;
    if (!fin.read_int(T)) return 0;

    const long double PI = acosl(-1.0L);
    vector<Point> pts;
    vector<Point> lower;
    pts.reserve(400005);
    lower.reserve(400005);

    while (T--) {
        int n;
        fin.read_int(n);
        pts.clear();
        for (int i = 0; i < n; ++i) {
            long long x, y;
            fin.read_int(x);
            fin.read_int(y);
            pts.push_back({x, y});
            pts.push_back({-x, -y});
        }

        sort(pts.begin(), pts.end());
        pts.erase(unique(pts.begin(), pts.end()), pts.end());

        if (pts.size() <= 1) {
            printf("0.000000000000\n");
            continue;
        }

        lower.clear();
        for (const auto& p : pts) {
            while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), p) <= 0) {
                lower.pop_back();
            }
            lower.push_back(p);
        }

        long double half_perim = 0.0L;
        long double comp = 0.0L;
        for (size_t i = 0; i + 1 < lower.size(); ++i) {
            const auto& a = lower[i];
            const auto& b = lower[i + 1];
            long double len = hypotl((long double)(b.x - a.x), (long double)(b.y - a.y));
            long double y = len - comp;
            long double t = half_perim + y;
            comp = (t - half_perim) - y;
            half_perim = t;
        }

        printf("%.12Lf\n", half_perim / PI);
    }
    return 0;
}
