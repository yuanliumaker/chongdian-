// ============================================================================
// 02 万能引用与完美转发
// 编译: g++ -std=c++17 02_perfect_forwarding.cpp -o 02_perfect_forwarding
// 运行: ./02_perfect_forwarding (Linux/Mac) 或 .\02_perfect_forwarding.exe (Windows)
// ============================================================================
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <utility>

class Widget {
public:
    Widget(int a, std::string b) : a_(a), b_(std::move(b)) {
        std::cout << "Widget(" << a_ << ", " << b_ << ")\n";
    }
private:
    int a_;
    std::string b_;
};

// 完美转发工厂：把任意构造参数原样转发给 T
template <typename T, typename... Args>
std::unique_ptr<T> my_make(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

void sink(std::string&& s) { std::cout << "右值版本: " << s << "\n"; }
void sink(std::string&  s) { std::cout << "左值版本: " << s << "\n"; }

// 完美转发：按 T 还原参数原来的值类别
template <typename T>
void relay(T&& t) {
    sink(std::forward<T>(t));
}

int main() {
    auto w = my_make<Widget>(42, std::string("hello"));

    std::string s = "lvalue";
    relay(s);                      // 调用 左值版本
    relay(std::string("rvalue"));  // 调用 右值版本

    // 转发到容器，避免临时对象
    std::vector<std::string> v;
    v.push_back(s);               // 拷贝
    v.push_back(std::move(s));    // 移动
    v.emplace_back(10, 'x');      // 原地构造，最省
}
