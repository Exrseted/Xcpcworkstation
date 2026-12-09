#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<pair<double, double>> pts(n);
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].first >> pts[i].second;
    }
    int steps = max(20, min(500, 100000 / max(1, n)));
    const double PI = acos(-1.0);
    double sum = 0.0;
    for (int k = 0; k < steps; ++k) {
        double phi = PI * (k + 0.5) / steps;
        double c = cos(phi), s = sin(phi);
        double mx = 0.0;
        for (int i = 0; i < n; ++i) {
            double v = fabs(pts[i].first * c + pts[i].second * s);
            if (v > mx) mx = v;
        }
        sum += mx;
    }
    cout << fixed << setprecision(12) << (sum / steps) << '\n';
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
