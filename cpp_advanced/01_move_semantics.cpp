// ============================================================================
// 01 右值引用与移动语义
// 编译: g++ -std=c++17 01_move_semantics.cpp -o 01_move_semantics
// 运行: ./01_move_semantics (Linux/Mac) 或 .\01_move_semantics.exe (Windows)
// ============================================================================
#include <iostream>
#include <cstring>
#include <utility>

class Buffer {
public:
    explicit Buffer(size_t n) : size_(n), data_(new char[n]) {
        std::cout << "构造 " << size_ << " 字节\n";
    }

    // 拷贝构造：深拷贝
    Buffer(const Buffer& o) : size_(o.size_), data_(new char[o.size_]) {
        std::memcpy(data_, o.data_, size_);
        std::cout << "拷贝构造\n";
    }

    // 移动构造：直接"偷"指针，源对象置空
    Buffer(Buffer&& o) noexcept : size_(o.size_), data_(o.data_) {
        o.size_ = 0;
        o.data_ = nullptr;
        std::cout << "移动构造\n";
    }

    Buffer& operator=(const Buffer& o) {
        if (this != &o) {
            delete[] data_;
            size_ = o.size_;
            data_ = new char[size_];
            std::memcpy(data_, o.data_, size_);
        }
        std::cout << "拷贝赋值\n";
        return *this;
    }

    Buffer& operator=(Buffer&& o) noexcept {
        if (this != &o) {
            delete[] data_;
            size_ = o.size_;
            data_ = o.data_;
            o.size_ = 0;
            o.data_ = nullptr;
        }
        std::cout << "移动赋值\n";
        return *this;
    }

    ~Buffer() { delete[] data_; }

private:
    size_t size_;
    char*  data_;
};

Buffer make() {
    Buffer b(1024);
    return b;        // 返回局部变量 → 触发移动（或 NRVO 直接原地构造）
}

int main() {
    Buffer a = make();          // 移动构造
    Buffer b = a;               // 拷贝构造
    Buffer c = std::move(a);    // 强制移动，此后 a 为空，不要再使用 a
    b = make();                 // 移动赋值
}
