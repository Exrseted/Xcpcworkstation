// TODO: 按本题题面实现随机数据生成器
#include "testlib.h"
#include <iostream>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int a = rnd.next(0, n);
    int b = rnd.next(0, n);
    std::cout << a << ' ' << b << '\n';
    return 0;
}
