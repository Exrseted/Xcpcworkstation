// TODO: 按本题题面实现标程
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long long a, b;
    if (std::cin >> a >> b) {
        std::cout << (a + b) << '\n';
    }
    return 0;
}
