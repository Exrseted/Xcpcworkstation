#include "testlib.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Vec {
    long long a, b;
};

static vector<Vec> build_coprime_vectors(int need) {
    vector<Vec> v;
    v.reserve(need + 1000);
    for (int s = 2; (int)v.size() < need; ++s) {
        for (int a = 1; a < s && (int)v.size() < need; ++a) {
            int b = s - a;
            if (std::gcd(a, b) == 1) {
                v.push_back({a, b});
            }
        }
    }
    sort(v.begin(), v.end(), [](const Vec& u, const Vec& w) {
        return u.b * w.a < w.b * u.a;
    });
    return v;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int n = opt<int>("n", 200000);
    string mode = opt<string>("mode", "full_arc");
    const long long MAXC = 1000000000LL;

    vector<pair<long long, long long>> pts;
    pts.reserve(n);

    if (mode == "quarter_arc") {
        auto vecs = build_coprime_vectors(n);
        long long sum_a = 0, sum_b = 0;
        for (const auto& v : vecs) {
            sum_a += v.a;
            sum_b += v.b;
        }
        long long scale = MAXC / max(sum_a, sum_b);
        if (scale < 1) scale = 1;

        long long x = 0, y = sum_b;
        for (const auto& v : vecs) {
            x += v.a;
            y -= v.b;
            pts.push_back({x * scale, y * scale});
        }
        shuffle(pts.begin(), pts.end());
    } else if (mode == "full_arc") {
        int half = n / 2;
        auto vecs = build_coprime_vectors(half);
        long long sum_a = 0, sum_b = 0;
        for (const auto& v : vecs) {
            sum_a += v.a;
            sum_b += v.b;
        }
        long long scale = MAXC / max(sum_a, sum_b);
        if (scale < 1) scale = 1;

        long long x = 0, y = sum_b;
        for (int i = 0; i < half; ++i) {
            x += vecs[i].a;
            y -= vecs[i].b;
            pts.push_back({x * scale, y * scale});
        }
        for (int i = half - 1; i >= 0; --i) {
            x -= vecs[i].a;
            y -= vecs[i].b;
            pts.push_back({x * scale, y * scale});
        }
        while ((int)pts.size() < n) {
            pts.push_back({0, 0});
        }
        shuffle(pts.begin(), pts.end());
    } else if (mode == "hull_with_noise") {
        int hull_n = n / 2;
        int half = hull_n / 2;
        auto vecs = build_coprime_vectors(half);
        long long sum_a = 0, sum_b = 0;
        for (const auto& v : vecs) {
            sum_a += v.a;
            sum_b += v.b;
        }
        long long scale = MAXC / max(sum_a, sum_b);
        if (scale < 1) scale = 1;

        long long x = 0, y = sum_b;
        for (int i = 0; i < half; ++i) {
            x += vecs[i].a;
            y -= vecs[i].b;
            pts.push_back({x * scale, y * scale});
        }
        for (int i = half - 1; i >= 0; --i) {
            x -= vecs[i].a;
            y -= vecs[i].b;
            pts.push_back({x * scale, y * scale});
        }
        long long rx = max(1LL, (sum_a * scale) / 2);
        long long ry = max(1LL, (sum_b * scale) / 2);
        while ((int)pts.size() < n) {
            long long px = rnd.next(-rx, rx);
            long long py = rnd.next(-ry, ry);
            pts.push_back({px, py});
        }
        shuffle(pts.begin(), pts.end());
    } else if (mode == "thin_needle") {
        // Multiple thin-needle and high-aspect-ratio test cases packed into one file
        int T = 20;
        int per = n / T;
        cout << T << '\n';
        for (int tc = 0; tc < T; ++tc) {
            int cur_n = (tc + 1 == T ? n - per * (T - 1) : per);
            cout << cur_n << '\n';
            long long vx = rnd.next(1LL, MAXC);
            long long vy = rnd.next(-MAXC, MAXC);
            if (tc == 0) { vx = MAXC; vy = 0; }
            if (tc == 1) { vx = MAXC; vy = MAXC; }
            // Put extreme endpoints and tiny perpendicular offsets
            long long ox = (vy == 0 ? 0 : (vy > 0 ? -1 : 1));
            long long oy = (vx == 0 ? 1 : 1);
            for (int i = 0; i < cur_n; ++i) {
                if (i == 0) {
                    cout << vx << ' ' << vy << '\n';
                } else if (i == 1) {
                    long long w = rnd.next(1LL, 100000LL);
                    long long px = max(-MAXC, min(MAXC, ox * w));
                    long long py = max(-MAXC, min(MAXC, oy * w));
                    cout << px << ' ' << py << '\n';
                } else {
                    double t = rnd.next(-1.0, 1.0);
                    long long px = (long long)llround(t * vx) + rnd.next(-5LL, 5LL);
                    long long py = (long long)llround(t * vy) + rnd.next(-5LL, 5LL);
                    px = max(-MAXC, min(MAXC, px));
                    py = max(-MAXC, min(MAXC, py));
                    cout << px << ' ' << py << '\n';
                }
            }
        }
        return 0;
    } else if (mode == "anti_int_overflow") {
        // Points clustered near all 4 extreme corners +/-10^9 plus a scaled strict hull
        int hull_n = n / 2;
        int half = hull_n / 2;
        auto vecs = build_coprime_vectors(half);
        long long sum_a = 0, sum_b = 0;
        for (const auto& v : vecs) {
            sum_a += v.a;
            sum_b += v.b;
        }
        long long scale = (MAXC - 1000) / max(sum_a, sum_b);
        if (scale < 1) scale = 1;
        long long x = 0, y = sum_b;
        for (int i = 0; i < half; ++i) {
            x += vecs[i].a;
            y -= vecs[i].b;
            pts.push_back({x * scale, y * scale});
        }
        for (int i = half - 1; i >= 0; --i) {
            x -= vecs[i].a;
            y -= vecs[i].b;
            pts.push_back({x * scale, y * scale});
        }
        const long long corners[4][2] = {
            {MAXC, MAXC}, {MAXC, -MAXC}, {-MAXC, MAXC}, {-MAXC, -MAXC}
        };
        while ((int)pts.size() < n) {
            int c = rnd.next(0, 3);
            long long px = corners[c][0] + (corners[c][0] > 0 ? -rnd.next(0, 50000) : rnd.next(0, 50000));
            long long py = corners[c][1] + (corners[c][1] > 0 ? -rnd.next(0, 50000) : rnd.next(0, 50000));
            pts.push_back({px, py});
        }
        shuffle(pts.begin(), pts.end());
    } else {
        quitf(_fail, "unknown mode: %s", mode.c_str());
    }

    cout << 1 << '\n';
    cout << pts.size() << '\n';
    for (const auto& [px, py] : pts) {
        cout << px << ' ' << py << '\n';
    }
    return 0;
}
