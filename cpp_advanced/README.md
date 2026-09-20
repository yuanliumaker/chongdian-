# C++ 高阶教程 — 示例代码

本目录包含 10 个独立可编译的 `.cpp` 文件，每个文件对应一个高阶主题，与教程一一对应。

## 文件列表

| 文件 | 主题 | 所需标准 |
|---|---|---|
| `01_move_semantics.cpp` | 右值引用与移动语义 | C++17 |
| `02_perfect_forwarding.cpp` | 万能引用与完美转发 | C++17 |
| `03_smart_pointers.cpp` | RAII 与智能指针（循环引用、自定义删除器） | C++17 |
| `04_template_metaprogramming.cpp` | 模板元编程（变参/折叠/`if constexpr`/SFINAE） | C++17 |
| `05_concepts.cpp` | C++20 Concepts | C++20 |
| `06_lambda.cpp` | Lambda 进阶 | C++17 |
| `07_crtp.cpp` | CRTP 静态多态 | C++17 |
| `08_constexpr.cpp` | `constexpr` 进阶 | C++20 |
| `09_concurrency.cpp` | 并发编程（thread/async/atomic） | C++17 |
| `10_ranges_span.cpp` | C++20 Ranges 与 `span` | C++20 |

## 编译与运行

### GCC / Clang（推荐）

```bash
# 单个文件（以 01 为例）
g++ -std=c++17 01_move_semantics.cpp -o 01_move_semantics
./01_move_semantics

# 需要 C++20 的文件（05 / 08 / 10）
g++ -std=c++20 05_concepts.cpp -o 05_concepts
./05_concepts

# 09 并发需要链接 pthread
g++ -std=c++17 09_concurrency.cpp -o 09_concurrency -pthread
./09_concurrency
```

### MSVC（Windows）

```powershell
cl /EHsc /std:c++17 01_move_semantics.cpp
.\01_move_semantics.exe
```

## 一键编译全部（Windows PowerShell）

如果你装了 MinGW 的 `g++`，可以在本目录运行：

```powershell
# 需要 C++20 的：05 08 10；需要 pthread 的：09；其余用 C++17
$c17 = @('01_move_semantics','02_perfect_forwarding','03_smart_pointers','04_template_metaprogramming','06_lambda','07_crtp')
$c20 = @('05_concepts','08_constexpr','10_ranges_span')

foreach ($n in $c17) { g++ -std=c++17 "$n.cpp" -o "$n.exe" }
foreach ($n in $c20) { g++ -std=c++20 "$n.cpp" -o "$n.exe" }
g++ -std=c++17 09_concurrency.cpp -o 09_concurrency.exe
Write-Host "全部编译完成"
```

## 说明

- 每个文件头部都写明了编译命令和标准，直接复制即可。
- `03_smart_pointers.cpp` 运行时会创建一个 `t.txt` 空文件（自定义删除器示例），可忽略或删除。
- 想验证「写错了会发生什么」，可以把 `05_concepts.cpp` 里注释掉的非法调用取消注释，观察 Concepts 相比 SFINAE 更友好的报错。
