#include "testlib.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

using namespace std;

static vector<pair<long long, long long>> gen_case(int n, long long maxc, const string& mode) {
    vector<pair<long long, long long>> pts;
    pts.reserve(n);

    if (mode == "uniform") {
        for (int i = 0; i < n; ++i) {
            pts.push_back({rnd.next(-maxc, maxc), rnd.next(-maxc, maxc)});
        }
    } else if (mode == "quad1") {
        for (int i = 0; i < n; ++i) {
            pts.push_back({rnd.next(0LL, maxc), rnd.next(0LL, maxc)});
        }
    } else if (mode == "all_origin") {
        for (int i = 0; i < n; ++i) {
            pts.push_back({0, 0});
        }
    } else if (mode == "same_point") {
        long long x = rnd.next(-maxc, maxc);
        long long y = rnd.next(-maxc, maxc);
        if (x == 0 && y == 0) x = maxc;
        for (int i = 0; i < n; ++i) {
            if (rnd.next(0, 9) == 0) pts.push_back({0, 0});
            else if (rnd.next(0, 4) == 0) pts.push_back({-x, -y});
            else pts.push_back({x, y});
        }
    } else if (mode == "collinear_origin") {
        long long dx = rnd.next(-1000LL, 1000LL);
        long long dy = rnd.next(-1000LL, 1000LL);
        if (dx == 0 && dy == 0) dx = 1;
        long long lim = maxc / max(abs(dx), abs(dy));
        for (int i = 0; i < n; ++i) {
            long long k = rnd.next(-lim, lim);
            pts.push_back({k * dx, k * dy});
        }
    } else if (mode == "collinear_offset") {
        if (rnd.next(0, 1) == 0) {
            // Horizontal or vertical non-origin line
            long long fixed_v = rnd.next(1LL, maxc);
            if (rnd.next(0, 1)) fixed_v = -fixed_v;
            bool horiz = rnd.next(0, 1) == 0;
            for (int i = 0; i < n; ++i) {
                long long v = rnd.next(-maxc, maxc);
                if (horiz) pts.push_back({v, fixed_v});
                else pts.push_back({fixed_v, v});
            }
        } else {
            long long dx = rnd.next(-500LL, 500LL);
            long long dy = rnd.next(-500LL, 500LL);
            if (dx == 0 && dy == 0) dx = 1;
            long long base_x = rnd.next(-maxc / 2, maxc / 2);
            long long base_y = rnd.next(-maxc / 2, maxc / 2);
            long long lim = (maxc / 2) / max(abs(dx), abs(dy));
            for (int i = 0; i < n; ++i) {
                long long k = rnd.next(-lim, lim);
                pts.push_back({base_x + k * dx, base_y + k * dy});
            }
        }
    } else if (mode == "circle_noisy") {
        const double PI = acos(-1.0);
        double R = (double)maxc * 0.98;
        for (int i = 0; i < n; ++i) {
            double ang = rnd.next(0.0, 2.0 * PI);
            double r = R * rnd.next(0.95, 1.0);
            long long x = (long long)llround(r * cos(ang));
            long long y = (long long)llround(r * sin(ang));
            x = max(-maxc, min(maxc, x));
            y = max(-maxc, min(maxc, y));
            pts.push_back({x, y});
        }
    } else {
        quitf(_fail, "unknown case mode: %s", mode.c_str());
    }
    return pts;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int T = opt<int>("t", 1);
    int sum_n = opt<int>("sum-n", -1);
    int fixed_n = opt<int>("n", 10);
    long long maxc = opt<long long>("max-coord", 1000000000LL);
    string mode = opt<string>("mode", "uniform");

    vector<int> ns(T, 1);
    if (sum_n < 0) {
        for (int i = 0; i < T; ++i) ns[i] = fixed_n;
    } else {
        ensuref(sum_n >= T, "sum-n (%d) must be >= t (%d)", sum_n, T);
        int rem = sum_n - T;
        if (mode == "skew_t") {
            // Mostly tiny n (1..3) with a few huge n cases
            int big_cnt = min(T, max(1, T / 500));
            vector<int> big_idx;
            for (int i = 0; i < big_cnt; ++i) {
                big_idx.push_back(rnd.next(0, T - 1));
            }
            for (int i = 0; i < T && rem > 0; ++i) {
                int add = rnd.next(0, min(2, rem));
                ns[i] += add;
                rem -= add;
            }
            for (int idx : big_idx) {
                if (rem <= 0) break;
                int add = (idx == big_idx.back()) ? rem : rnd.next(0, rem);
                ns[idx] += add;
                rem -= add;
            }
            if (rem > 0) ns[0] += rem;
        } else {
            // Random partition of rem across T cases
            vector<int> cuts;
            cuts.reserve(T + 1);
            cuts.push_back(0);
            cuts.push_back(rem);
            for (int i = 0; i < T - 1; ++i) {
                cuts.push_back(rnd.next(0, rem));
            }
            sort(cuts.begin(), cuts.end());
            for (int i = 0; i < T; ++i) {
                ns[i] += cuts[i + 1] - cuts[i];
            }
        }
    }

    const vector<string> submodes = {
        "uniform", "quad1", "collinear_origin", "collinear_offset",
        "circle_noisy", "same_point", "all_origin"
    };

    cout << T << '\n';
    for (int tc = 0; tc < T; ++tc) {
        string cur_mode = mode;
        if (mode == "mixed" || mode == "skew_t") {
            int pick = rnd.next(0, 99);
            if (pick < 35) cur_mode = "uniform";
            else if (pick < 55) cur_mode = "quad1";
            else if (pick < 70) cur_mode = "circle_noisy";
            else if (pick < 80) cur_mode = "collinear_origin";
            else if (pick < 90) cur_mode = "collinear_offset";
            else if (pick < 96) cur_mode = "same_point";
            else cur_mode = "all_origin";
        }
        auto pts = gen_case(ns[tc], maxc, cur_mode);
        cout << ns[tc] << '\n';
        for (const auto& [x, y] : pts) {
            cout << x << ' ' << y << '\n';
        }
    }
    return 0;
}
