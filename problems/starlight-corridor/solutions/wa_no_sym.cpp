#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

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

void solve() {
    int n;
    cin >> n;
    vector<Point> pts;
    pts.reserve(n + 1);
    pts.push_back({0, 0});
    for (int i = 0; i < n; ++i) {
        long long x, y;
        cin >> x >> y;
        pts.push_back({x, y});
    }
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());

    int m = (int)pts.size();
    if (m <= 1) {
        cout << "0.000000000000\n";
        return;
    }

    vector<Point> lower, upper;
    for (const auto& p : pts) {
        while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), p) <= 0) {
            lower.pop_back();
        }
        lower.push_back(p);
    }
    for (int i = m - 1; i >= 0; --i) {
        const auto& p = pts[i];
        while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), p) <= 0) {
            upper.pop_back();
        }
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());

    int h = (int)lower.size();
    long double perim = 0.0L;
    for (int i = 0; i < h; ++i) {
        const auto& a = lower[i];
        const auto& b = lower[(i + 1) % h];
        perim += hypotl((long double)(b.x - a.x), (long double)(b.y - a.y));
    }

    const long double TWO_PI = 2.0L * acosl(-1.0L);
    cout << fixed << setprecision(12) << (perim / TWO_PI) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (cin >> T) {
        while (T--) solve();
    }
    return 0;
}
