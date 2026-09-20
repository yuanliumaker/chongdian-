// ============================================================================
// 06 Lambda 进阶（引用捕获、可变、初始化捕获、泛型、高阶、递归）
// 编译: g++ -std=c++17 06_lambda.cpp -o 06_lambda
// 运行: ./06_lambda (Linux/Mac) 或 .\06_lambda.exe (Windows)
// ============================================================================
#include <iostream>
#include <functional>
#include <memory>

int main() {
    int a = 10;

    // 1. 按引用捕获（默认 [&]）
    auto ref = [&] { return a + 1; };

    // 2. 可变 lambda：可以修改按值捕获的副本（不影响原变量）
    auto mut = [a]() mutable { return ++a; };

    // 3. 初始化捕获（C++14）：捕获表达式结果，常用于移动捕获
    auto p   = std::make_unique<int>(42);
    auto own = [q = std::move(p)]() { return *q; };

    // 4. 泛型 lambda（C++14）：参数类型自动推导
    auto twice = [](auto x) { return x + x; };

    // 5. 高阶函数：返回 lambda
    auto adder = [](int n) { return [n](int x) { return x + n; }; };

    std::cout << "ref()         = " << ref() << "\n";
    int r1 = mut();
    int r2 = mut();
    std::cout << "mut() twice   = " << r1 << " " << r2 << "\n";
    std::cout << "own()         = " << own() << "\n";
    std::cout << "twice(3.5)    = " << twice(3.5) << "\n";
    std::cout << "adder(5)(10)  = " << adder(5)(10) << "\n";

    // 6. 递归 lambda：用 std::function 兜住自引用
    std::function<int(int)> fact = [&](int n) {
        return n <= 1 ? 1 : n * fact(n - 1);
    };
    std::cout << "fact(5)       = " << fact(5) << "\n";
}
