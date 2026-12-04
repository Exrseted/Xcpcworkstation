// TODO: 按本题题面实现输入校验器
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int a = inf.readInt(0, 1'000'000'000, "a");
    inf.readSpace();
    int b = inf.readInt(0, 1'000'000'000, "b");
    inf.readEoln();
    inf.readEof();
    (void)a;
    (void)b;
    return 0;
}
