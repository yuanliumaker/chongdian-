// ============================================================================
// 08 constexpr 进阶（编译期求值、consteval、constexpr 容器）
// 编译: g++ -std=c++20 08_constexpr.cpp -o 08_constexpr
// 运行: ./08_constexpr (Linux/Mac) 或 .\08_constexpr.exe (Windows)
// ============================================================================
#include <array>
#include <iostream>

// constexpr 函数：编译期/运行期都能调用
constexpr int fib(int n) {
    return n <= 1 ? n : fib(n - 1) + fib(n - 2);
}

// consteval（C++20）：只能编译期求值
consteval int square(int n) { return n * n; }

int main() {
    // 编译期算好，static_assert 验证
    constexpr int f10 = fib(10);
    static_assert(f10 == 55);

    // constexpr 容器
    constexpr std::array<int, 5> arr{1, 2, 3, 4, 5};
    static_assert(arr[2] == 3);
    static_assert(arr.size() == 5);

    // consteval 必须编译期
    constexpr int s = square(4);
    static_assert(s == 16);

    int runtime = 4;
    // int bad = square(runtime);  // 错误：consteval 不接受运行期参数

    std::cout << "fib(10)     = " << f10 << "\n";
    std::cout << "square(4)   = " << s << "\n";

    // 运行期也能调 constexpr 函数
    std::cout << "fib(runtime)= " << fib(runtime) << "\n";
}
