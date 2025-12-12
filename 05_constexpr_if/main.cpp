#include <iostream>
#include <type_traits>
#include <string>

// 1. 基本的constexpr if示例
template <typename T>
void print_type_info(const T& value) {
    if constexpr (std::is_integral_v<T>) {
        std::cout << "Integral type: " << value << std::endl;
    } else if constexpr (std::is_floating_point_v<T>) {
        std::cout << "Floating point type: " << value << std::endl;
    } else if constexpr (std::is_same_v<T, std::string>) {
        std::cout << "String type: " << value << std::endl;
    } else {
        std::cout << "Other type" << std::endl;
    }
}

// 2. 编译时函数重载
template <typename T>
auto get_value(const T& t) {
    if constexpr (std::is_pointer_v<T>) {
        return *t;  // 解引用指针
    } else {
        return t;   // 直接返回值
    }
}

// 3. 递归模板与constexpr if
template <typename T, typename... Args>
void print_all(const T& first, const Args&... rest) {
    std::cout << first;
    if constexpr (sizeof...(Args) > 0) {
        std::cout << ", ";
        print_all(rest...);  // 只有当还有参数时才递归
    } else {
        std::cout << std::endl;
    }
}

// 4. 条件返回类型
template <typename T>
auto square(const T& value) {
    if constexpr (std::is_integral_v<T>) {
        return value * value;  // 返回T类型
    } else if constexpr (std::is_floating_point_v<T>) {
        return value * value;  // 返回T类型
    } else {
        return static_cast<int>(value) * static_cast<int>(value);  // 返回int类型
    }
}

// 5. 在类模板中使用constexpr if
template <typename T>
class Container {
private:
    T data;

public:
    Container(const T& d) : data(d) {}

    // 条件成员函数
    void process() {
        if constexpr (std::is_arithmetic_v<T>) {
            data *= 2;
            std::cout << "Processed arithmetic data: " << data << std::endl;
        } else {
            std::cout << "Cannot process non-arithmetic data: " << data << std::endl;
        }
    }

    // 条件类型别名
    using value_type = T;
    using processed_type = std::conditional_t<std::is_arithmetic_v<T>, T, void>;
};

// 6.  constexpr if与SFINAE对比
template <typename T>
std::enable_if_t<std::is_integral_v<T>, T> add_one(const T& x) {
    return x + 1;
}

template <typename T>
std::enable_if_t<std::is_floating_point_v<T>, T> add_one(const T& x) {
    return x + 1.0;
}

// 使用constexpr if实现相同功能
template <typename T>
auto add_one_constexpr(const T& x) {
    if constexpr (std::is_integral_v<T>) {
        return x + 1;
    } else if constexpr (std::is_floating_point_v<T>) {
        return x + 1.0;
    }
}

int main() {
    // 测试基本的constexpr if
    std::cout << "1. 基本的constexpr if：" << std::endl;
    print_type_info(42);
    print_type_info(3.14);
    print_type_info(std::string("Hello"));
    print_type_info(nullptr);

    // 测试编译时函数重载
    std::cout << "\n2. 编译时函数重载：" << std::endl;
    int x = 10;
    int* ptr = &x;
    std::cout << "get_value(x): " << get_value(x) << std::endl;
    std::cout << "get_value(ptr): " << get_value(ptr) << std::endl;

    // 测试递归模板与constexpr if
    std::cout << "\n3. 递归模板与constexpr if：" << std::endl;
    print_all(1, 2.5, std::string("three"), 4);

    // 测试条件返回类型
    std::cout << "\n4. 条件返回类型：" << std::endl;
    std::cout << "square(5): " << square(5) << std::endl;
    std::cout << "square(3.5): " << square(3.5) << std::endl;
    std::cout << "square('a'): " << square('a') << std::endl;

    // 测试类模板中的constexpr if
    std::cout << "\n5. 类模板中的constexpr if：" << std::endl;
    Container<int> int_container(10);
    int_container.process();

    Container<std::string> string_container("test");
    string_container.process();

    // 测试constexpr if与SFINAE对比
    std::cout << "\n6. constexpr if与SFINAE对比：" << std::endl;
    std::cout << "add_one(5): " << add_one(5) << std::endl;
    std::cout << "add_one(3.14): " << add_one(3.14) << std::endl;
    std::cout << "add_one_constexpr(5): " << add_one_constexpr(5) << std::endl;
    std::cout << "add_one_constexpr(3.14): " << add_one_constexpr(3.14) << std::endl;

    return 0;
}