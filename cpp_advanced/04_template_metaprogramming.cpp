// ============================================================================
// 04 模板元编程（变参模板、折叠表达式、if constexpr、类型萃取/SFINAE）
// 编译: g++ -std=c++17 04_template_metaprogramming.cpp -o 04_template_metaprogramming
// 运行: ./04_template_metaprogramming (Linux/Mac) 或 .\04_template_metaprogramming.exe (Windows)
// ============================================================================
#include <iostream>
#include <type_traits>
#include <string>

// ---------- 变参模板：递归展开 ----------
template <typename T>
T sum(T v) { return v; }

template <typename T, typename... Args>
T sum(T first, Args... rest) {
    return first + sum(rest...);
}

// ---------- C++17 折叠表达式 ----------
template <typename... Args>
auto sum_fold(Args... args) {
    return (args + ...);            // 一元右折叠
}

template <typename... Args>
void print_all(Args... args) {
    (std::cout << ... << args);     // 逗号折叠：逐个输出
    std::cout << "\n";
}

// ---------- if constexpr：编译期分支 ----------
template <typename T>
auto deref_if_pointer(T t) {
    if constexpr (std::is_pointer_v<T>)
        return *t;          // T 不是指针时这条分支不会被实例化
    else
        return t;
}

// ---------- 类型萃取 + SFINAE ----------
// 只对整数类型启用
template <typename T>
std::enable_if_t<std::is_integral_v<T>, T> twice(T v) {
    return v * 2;
}

// 只对浮点类型启用
template <typename T>
std::enable_if_t<std::is_floating_point_v<T>, T> twice(T v) {
    return v * 2.0;
}

int main() {
    std::cout << "sum(1,2,3,4)        = " << sum(1, 2, 3, 4) << "\n";
    std::cout << "sum_fold(1,2,3,4)   = " << sum_fold(1, 2, 3, 4) << "\n";
    std::cout << "print_all: ";
    print_all(1, 2.5, "hello");

    int x = 10;
    std::cout << "deref(&x) = " << deref_if_pointer(&x) << "\n";
    std::cout << "deref(5)  = " << deref_if_pointer(5)  << "\n";

    std::cout << "twice(3)    = " << twice(3)    << "\n";
    std::cout << "twice(3.14) = " << twice(3.14) << "\n";
}
