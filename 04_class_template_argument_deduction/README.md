# C++17 类模板参数推导 (Class Template Argument Deduction, CTAD)

## 特性简介

类模板参数推导 (CTAD) 是 C++17 引入的一项重要特性，它允许编译器自动推导类模板的模板参数，从而简化代码编写。在此之前，当我们创建类模板实例时，必须显式指定所有模板参数，即使这些参数可以从构造函数的参数中推导出来。

## 解决的问题

在 C++17 之前，我们必须这样写代码：
```cpp
std::pair<int, std::string> p(1, "hello");
std::vector<int> v = {1, 2, 3, 4, 5};
std::map<std::string, int> m = {{"apple", 10}, {"banana", 20}};
```

这些代码中，模板参数（如 `int`, `std::string`）是冗余的，因为编译器可以从构造函数的参数中自动推导出来。

## 特性优点

1. **减少代码冗余**：无需显式指定可以推导的模板参数
2. **提高代码可读性**：代码更简洁，重点更突出
3. **减少错误**：避免因手动指定模板参数而产生的错误
4. **统一语法**：与函数模板的自动推导保持一致的语法风格

## 适用场景

1. **创建 STL 容器时**：如 `std::vector`, `std::map`, `std::pair`, `std::tuple` 等
2. **使用自定义模板类时**：简化用户代码，提高库的易用性
3. **处理多个构造函数时**：CTAD 可以根据不同构造函数的参数自动推导模板参数
4. **继承场景**：在继承体系中使用模板类时也能受益于 CTAD

## 示例代码说明

本示例展示了 CTAD 的多种用法：

1. **基本的 CTAD**：展示了简单模板类 `Pair` 的参数推导
2. **STL 容器的 CTAD**：展示了标准库容器如何使用 CTAD
3. **自定义类的 CTAD**：展示了复杂自定义模板类 `MyVector` 的参数推导
4. **继承和 CTAD**：展示了在继承体系中使用 CTAD

## 编译和运行

```bash
mkdir -p build
cd build
cmake ..
make -j4
./class_template_argument_deduction
```

## 输出示例

```
1. 基本的CTAD：
Pair: 10, hello
Pair: 3.14, 1

2. STL容器的CTAD：
Vector size: 5
Map size: 2
Tuple elements: 1, hello, 3.14

3. 自定义类的CTAD：
MyVector v2: 10 20 30 40 50 
MyVector v3: 1 2 3 

4. 继承和CTAD：
Derived value: 100
Derived value: CTAD with inheritance
```

## 注意事项

1. **默认构造函数**：如果类模板只有默认构造函数，CTAD 将无法推导模板参数，必须显式指定
2. **复杂构造函数**：对于复杂的构造函数，可能需要提供自定义推导指南
3. **编译器支持**：确保你的编译器支持 C++17 及以上标准

CTAD 是 C++17 中提高开发效率的重要特性之一，它使 C++ 代码更加简洁和现代化。