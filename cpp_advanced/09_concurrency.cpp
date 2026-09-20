// ============================================================================
// 09 并发编程（thread/mutex、async/future、atomic）
// 编译: g++ -std=c++17 09_concurrency.cpp -o 09_concurrency -pthread
// 运行: ./09_concurrency (Linux/Mac) 或 .\09_concurrency.exe (Windows)
// 注: MSVC 用 cl /EHsc /std:c++17 09_concurrency.cpp
// ============================================================================
#include <thread>
#include <mutex>
#include <atomic>
#include <future>
#include <vector>
#include <iostream>

// ---------- 1. thread + mutex ----------
std::mutex mtx;
int counter = 0;

void increment(int n) {
    for (int i = 0; i < n; ++i) {
        std::lock_guard<std::mutex> lock(mtx);  // RAII 自动加解锁
        ++counter;
    }
}

void thread_mutex_demo() {
    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i)
        threads.emplace_back(increment, 100000);
    for (auto& t : threads) t.join();
    std::cout << "counter = " << counter << " (期望 800000)\n";
}

// ---------- 2. async + future ----------
int heavy(int x) { return x * x; }

void async_demo() {
    // 异步执行，立即返回 future
    std::future<int> fut = std::async(std::launch::async, heavy, 21);
    // 主线程可做别的事……
    std::cout << "async 结果 = " << fut.get() << " (期望 441)\n";  // 阻塞等待
}

// ---------- 3. atomic ----------
std::atomic<int> atom{0};

void inc_atomic(int n) {
    for (int i = 0; i < n; ++i)
        atom.fetch_add(1, std::memory_order_relaxed);  // 无锁，比加 mutex 快
}

void atomic_demo() {
    std::thread t1(inc_atomic, 100000);
    std::thread t2(inc_atomic, 100000);
    t1.join(); t2.join();
    std::cout << "atom = " << atom.load() << " (期望 200000)\n";
}

int main() {
    std::cout << "--- thread + mutex ---\n";
    thread_mutex_demo();
    std::cout << "--- async + future ---\n";
    async_demo();
    std::cout << "--- atomic ---\n";
    atomic_demo();
}
