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

static inline __int128 dist2(const Point& a, const Point& b) {
    __int128 dx = b.x - a.x;
    __int128 dy = b.y - a.y;
    return dx * dx + dy * dy;
}

void solve() {
    int n;
    cin >> n;
    vector<Point> pts;
    pts.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        long long x, y;
        cin >> x >> y;
        pts.push_back({x, y});
        pts.push_back({-x, -y});
    }
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());

    int m = (int)pts.size();
    if (m <= 1) {
        cout << "0.000000000000\n";
        return;
    }

    vector<Point> hull;
    int cur = 0;
    do {
        hull.push_back(pts[cur]);
        int nxt = (cur == 0 ? 1 : 0);
        for (int i = 0; i < m; ++i) {
            if (i == cur || i == nxt) continue;
            __int128 c = cross(pts[cur], pts[nxt], pts[i]);
            if (c < 0 || (c == 0 && dist2(pts[cur], pts[i]) > dist2(pts[cur], pts[nxt]))) {
                nxt = i;
            }
        }
        cur = nxt;
    } while (cur != 0);

    int h = (int)hull.size();
    long double perim = 0.0L;
    for (int i = 0; i < h; ++i) {
        const auto& a = hull[i];
        const auto& b = hull[(i + 1) % h];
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
