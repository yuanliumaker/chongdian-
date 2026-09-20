// ============================================================================
// 05 C++20 Concepts（约束）
// 编译: g++ -std=c++20 05_concepts.cpp -o 05_concepts
// 运行: ./05_concepts (Linux/Mac) 或 .\05_concepts.exe (Windows)
// ============================================================================
#include <concepts>
#include <type_traits>
#include <iostream>
#include <string>

// 定义一个概念：算术类型
template <typename T>
concept Number = std::is_arithmetic_v<T>;

// 概念要求 + 组合：要求 a+b 合法且结果能转成 T
template <typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
};

// 用概念约束函数模板
template <Number T>
T square(T x) { return x * x; }

template <Addable T>
T add(T a, T b) { return a + b; }

int main() {
    std::cout << "square(4)  = " << square(4) << "\n";
    std::cout << "square(3.5)= " << square(3.5) << "\n";
    std::cout << "add(1, 2)  = " << add(1, 2) << "\n";

    // 下面两行取消注释会编译失败，且报错信息比 SFINAE 清晰得多：
    // square(std::string("hi"));
    // add(std::string("a"), std::string("b"));
}
