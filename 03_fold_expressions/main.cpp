#include <iostream>
#include <string>
#include <vector>

// 1. 一元左折叠：求和
template<typename... Args>
auto sum(Args&&... args) {
    return (... + args);  // 等价于 ((arg1 + arg2) + arg3) + ...
}

// 2. 一元右折叠：求积
template<typename... Args>
auto product(Args&&... args) {
    return (args * ...);  // 等价于 arg1 * (arg2 * (arg3 * ...))
}

// 3. 二元左折叠：带初始值的求和
template<typename... Args>
auto sum_with_initial(int initial, Args&&... args) {
    return (initial + ... + args);  // 等价于 (((initial + arg1) + arg2) + arg3) + ...
}

// 4. 二元右折叠：带初始值的乘积
template<typename... Args>
auto product_with_initial(int initial, Args&&... args) {
    return (args * ... * initial);  // 等价于 arg1 * (arg2 * (arg3 * ... * initial))
}

// 5. 字符串连接
template<typename... Args>
std::string concatenate(Args&&... args) {
    return (args + ... + std::string(""));  // 确保至少有一个std::string对象
}

// 6. 逻辑与
template<typename... Args>
bool all_true(Args&&... args) {
    return (... && args);
}

// 7. 逻辑或
template<typename... Args>
bool any_true(Args&&... args) {
    return (... || args);
}

// 8. 输出所有参数
void print_all() {
    std::cout << std::endl;
}

template<typename T, typename... Args>
void print_all(T&& first, Args&&... rest) {
    std::cout << first;
    ((std::cout << ", " << rest), ...);  // 逗号折叠表达式
    std::cout << std::endl;
}

// 9. 向容器添加元素
template<typename Container, typename... Args>
void push_all(Container& container, Args&&... args) {
    (container.push_back(std::forward<Args>(args)), ...);
}

int main() {
    // 测试求和
    std::cout << "Sum: " << sum(1, 2, 3, 4, 5) << std::endl;  // 15

    // 测试求积
    std::cout << "Product: " << product(1, 2, 3, 4) << std::endl;  // 24

    // 测试带初始值的求和
    std::cout << "Sum with initial: " << sum_with_initial(10, 1, 2, 3) << std::endl;  // 16

    // 测试带初始值的乘积
    std::cout << "Product with initial: " << product_with_initial(2, 3, 4) << std::endl;  // 24

    // 测试字符串连接
    std::cout << "Concatenated string: " << concatenate("Hello", " ", "World", "!") << std::endl;

    // 测试逻辑与
    std::cout << "All true: " << (all_true(true, true, true) ? "Yes" : "No") << std::endl;
    std::cout << "All true: " << (all_true(true, false, true) ? "Yes" : "No") << std::endl;

    // 测试逻辑或
    std::cout << "Any true: " << (any_true(false, false, true) ? "Yes" : "No") << std::endl;
    std::cout << "Any true: " << (any_true(false, false, false) ? "Yes" : "No") << std::endl;

    // 测试打印所有参数
    print_all(1, 2.5, "Hello", true);

    // 测试向容器添加元素
    std::vector<int> vec;
    push_all(vec, 1, 2, 3, 4, 5);
    std::cout << "Vector elements: ";
    for (int num : vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    return 0;
}