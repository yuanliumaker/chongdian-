// ============================================================================
// 10 C++20 Ranges 与 span
// 编译: g++ -std=c++20 10_ranges_span.cpp -o 10_ranges_span
// 运行: ./10_ranges_span (Linux/Mac) 或 .\10_ranges_span.exe (Windows)
// ============================================================================
#include <ranges>
#include <span>
#include <vector>
#include <iostream>

namespace views = std::views;

int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // 管道式：过滤 + 变换 + 取前几个（惰性求值，不产生中间容器）
    auto result = v
                | views::filter([](int x) { return x % 2 == 0; })  // 偶数
                | views::transform([](int x) { return x * x; })     // 平方
                | views::take(3);                                   // 前 3 个

    std::cout << "ranges 结果: ";
    for (int x : result) std::cout << x << " ";  // 4 16 36
    std::cout << "\n";

    // span：连续内存的轻量视图（无所有权），避免复制数组
    int raw[] = {1, 2, 3, 4, 5};
    std::span<int> s(raw);
    for (int& x : s) x *= 2;

    std::cout << "span 修改后: ";
    for (int x : raw) std::cout << x << " ";     // 2 4 6 8 10
    std::cout << "\n";
}
