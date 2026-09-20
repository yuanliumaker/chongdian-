// ============================================================================
// 07 CRTP 静态多态（编译期多态，零虚函数开销）
// 编译: g++ -std=c++17 07_crtp.cpp -o 07_crtp
// 运行: ./07_crtp (Linux/Mac) 或 .\07_crtp.exe (Windows)
// ============================================================================
#include <iostream>

// 基类模板：把派生类作为模板参数
template <typename Derived>
class Base {
public:
    void interface() {
        // 编译期把 this 转成 Derived 调用其实现 —— 零虚函数开销
        static_cast<Derived*>(this)->implementation();
    }
    void implementation() { std::cout << "Base 默认实现\n"; }
};

class DerivedA : public Base<DerivedA> {
public:
    void implementation() { std::cout << "DerivedA 实现\n"; }
};

class DerivedB : public Base<DerivedB> {
public:
    void implementation() { std::cout << "DerivedB 实现\n"; }
};

// 通过基类模板引用调用，编译期分派
template <typename T>
void run(Base<T>& b) { b.interface(); }

int main() {
    DerivedA a;
    DerivedB b;
    run(a);   // DerivedA 实现
    run(b);   // DerivedB 实现

    // 经典应用：std::enable_shared_from_this<T> 就是 CRTP 模式
}
