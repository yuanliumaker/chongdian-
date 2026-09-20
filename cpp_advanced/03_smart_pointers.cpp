// ============================================================================
// 03 RAII 与智能指针（含循环引用、自定义删除器）
// 编译: g++ -std=c++17 03_smart_pointers.cpp -o 03_smart_pointers
// 运行: ./03_smart_pointers (Linux/Mac) 或 .\03_smart_pointers.exe (Windows)
// ============================================================================
#include <iostream>
#include <memory>
#include <cstdio>

struct B; // 前置声明

struct A {
    std::shared_ptr<B> b;   // A 持有 B
    ~A() { std::cout << "A 析构\n"; }
};

struct B {
    std::weak_ptr<A> a;     // 关键：B 用 weak_ptr 观察 A，而不是 shared_ptr
    ~B() { std::cout << "B 析构\n"; }
};

void cycle_demo() {
    auto pa = std::make_shared<A>();
    auto pb = std::make_shared<B>();
    pa->b = pb;   // A → B
    pb->a = pa;   // B → A（弱引用，不增加计数）

    // 若 B::a 是 shared_ptr，则 pa/pb 相互持有，引用计数永远不为 0，
    // 函数结束后两个都不会析构 → 内存泄漏。用 weak_ptr 后正常析构。
    std::cout << "pa 引用计数: " << pa.use_count() << "\n";
}

void custom_deleter_demo() {
    // 自定义删除器：用 FILE* 演示非 new 资源
    std::unique_ptr<FILE, decltype(&std::fclose)> f(std::fopen("t.txt", "w"),
                                                    &std::fclose);
    // 数组
    std::unique_ptr<int[]> arr(new int[100]);

    // shared_ptr 的删除器不占类型大小
    std::shared_ptr<int> p(new int(42), [](int* x) { delete x; });
    std::cout << "自定义删除器示例创建成功\n";
}

int main() {
    std::cout << "--- 循环引用演示 ---\n";
    cycle_demo();
    std::cout << "--- 自定义删除器演示 ---\n";
    custom_deleter_demo();
}
