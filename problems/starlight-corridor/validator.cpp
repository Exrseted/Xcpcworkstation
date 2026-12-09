#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int T = inf.readInt(1, 10000, "T");
    inf.readEoln();

    long long sum_n = 0;
    for (int tc = 1; tc <= T; ++tc) {
        setTestCase(tc);
        int n = inf.readInt(1, 200000, "n");
        inf.readEoln();
        sum_n += n;
        ensuref(sum_n <= 200000, "sum of n (%lld) exceeds 200000", sum_n);

        for (int i = 1; i <= n; ++i) {
            inf.readInt(-1000000000, 1000000000, "x_i");
            inf.readSpace();
            inf.readInt(-1000000000, 1000000000, "y_i");
            inf.readEoln();
        }
    }
    inf.readEof();
    return 0;
}
