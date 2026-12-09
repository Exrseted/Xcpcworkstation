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

    if (pts.size() <= 1) {
        cout << "0.000000000000\n";
        return;
    }

    const long double PI = acosl(-1.0L);
    vector<long double> ev;
    ev.reserve(pts.size() * pts.size() / 2 + 2);
    ev.push_back(0.0L);
    ev.push_back(PI);

    int m = (int)pts.size();
    for (int i = 0; i < m; ++i) {
        for (int j = i + 1; j < m; ++j) {
            long long da = pts[i].x - pts[j].x;
            long long db = pts[i].y - pts[j].y;
            if (da == 0 && db == 0) continue;
            long double phi = atan2l((long double)da, (long double)(-db));
            while (phi < 0.0L) phi += PI;
            while (phi >= PI) phi -= PI;
            ev.push_back(phi);
        }
    }

    sort(ev.begin(), ev.end());
    long double total = 0.0L;
    for (size_t k = 0; k + 1 < ev.size(); ++k) {
        long double L = ev[k], R = ev[k + 1];
        if (R - L < 1e-14L) continue;
        long double mid = 0.5L * (L + R);
        long double cm = cosl(mid), sm = sinl(mid);
        int best = 0;
        long double best_val = (long double)pts[0].x * cm + (long double)pts[0].y * sm;
        for (int i = 1; i < m; ++i) {
            long double val = (long double)pts[i].x * cm + (long double)pts[i].y * sm;
            if (val > best_val) {
                best_val = val;
                best = i;
            }
        }
        total += (long double)pts[best].x * (sinl(R) - sinl(L))
               - (long double)pts[best].y * (cosl(R) - cosl(L));
    }

    cout << fixed << setprecision(12) << (total / PI) << '\n';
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
