# C++17 新特性学习项目

这个项目包含了 C++17 的主要新特性，每个特性都有一个独立的 CMake 子项目。

## 项目结构

每个特性都在一个独立的子目录中，包含：
- `CMakeLists.txt` - 项目配置文件
- `main.cpp` - 示例代码

## 特性列表

1. **结构化绑定 (Structured Bindings)**
2. **if/switch 语句中的初始化器**
3. **折叠表达式 (Fold Expressions)**
4. **类模板参数推导 (Class Template Argument Deduction)**
5. **constexpr if**
6. **内联变量 (Inline Variables)**
7. **嵌套命名空间 (Nested Namespaces)**
8. **初始化捕获 (Init Capture)**
9. **[[nodiscard]] 属性**
10. **std::optional**
11. **std::variant**
12. **std::any**
13. **std::string_view**
14. **std::filesystem**
15. **std::byte**
16. **std::invoke 和 std::apply**
17. **std::scoped_lock**
18. **std::string 的新方法 (starts_with/ends_with)**
19. **std::map 的新方法 (try_emplace/insert_or_assign)**

## 编译和运行

```bash
mkdir build
cd build
cmake ..
make

# 运行特定特性的示例
./structured_bindings/structured_bindings
```

## 要求

- CMake 3.10 或更高版本
- 支持 C++17 的编译器 (如 GCC 7+, Clang 5+, MSVC 2017+)