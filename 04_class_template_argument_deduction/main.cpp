#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <tuple>

// 1. 简单的模板类，展示基本的CTAD

template <typename T, typename U>
class Pair {
public:
    T first;
    U second;

    Pair(const T& f, const U& s) : first(f), second(s) {}
};

// 2. 自定义推导指南（如果需要更复杂的推导逻辑）
// 对于这个简单的例子，编译器可以自动生成推导指南，但我们展示如何显式定义它
template <typename T, typename U>
Pair(T, U) -> Pair<T, U>;

// 3. 更复杂的模板类，包含多个构造函数
template <typename T>
class MyVector {
private:
    std::vector<T> data;

public:
    // 构造函数1：默认构造
    MyVector() = default;

    // 构造函数2：从迭代器范围构造
    template <typename Iter>
    MyVector(Iter begin, Iter end) : data(begin, end) {}

    // 构造函数3：从初始化列表构造
    MyVector(std::initializer_list<T> init) : data(init) {}

    // 打印内容
    void print() const {
        for (const auto& item : data) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
    }
};

// 为MyVector提供推导指南，帮助编译器推导迭代器构造函数的T类型
template <typename Iter>
MyVector(Iter, Iter) -> MyVector<typename std::iterator_traits<Iter>::value_type>;

// 4. 继承和CTAD
template <typename T>
class Base {
public:
    T value;
    Base(T v) : value(v) {}
};

template <typename T>
class Derived : public Base<T> {
public:
    Derived(T v) : Base<T>(v) {}
};

// 为Derived提供推导指南
template <typename T>
Derived(T) -> Derived<T>;

int main() {
    // 基本的CTAD
    std::cout << "1. 基本的CTAD：" << std::endl;
    Pair p1(10, "hello");  // 自动推导为 Pair<int, const char*>
    std::cout << "Pair: " << p1.first << ", " << p1.second << std::endl;

    Pair p2(3.14, true);   // 自动推导为 Pair<double, bool>
    std::cout << "Pair: " << p2.first << ", " << p2.second << std::endl;

    // STL容器的CTAD
    std::cout << "\n2. STL容器的CTAD：" << std::endl;
    std::vector v1 = {1, 2, 3, 4, 5};  // 自动推导为 std::vector<int>
    std::cout << "Vector size: " << v1.size() << std::endl;

    std::map<std::string, int> m1 = {{"apple", 10}, {"banana", 20}};  // 显式指定模板参数类型
    std::cout << "Map size: " << m1.size() << std::endl;

    std::tuple t1(1, "hello", 3.14);  // 自动推导为 std::tuple<int, const char*, double>
    std::cout << "Tuple elements: " << std::get<0>(t1) << ", " << std::get<1>(t1) << ", " << std::get<2>(t1) << std::endl;

    // 自定义类的CTAD
    std::cout << "\n3. 自定义类的CTAD：" << std::endl;
    MyVector v2 = {10, 20, 30, 40, 50};  // 使用初始化列表构造，推导为 MyVector<int>
    std::cout << "MyVector v2: ";
    v2.print();

    std::vector<int> stl_vec = {1, 2, 3};
    MyVector v3(stl_vec.begin(), stl_vec.end());  // 使用迭代器构造，推导为 MyVector<int>
    std::cout << "MyVector v3: ";
    v3.print();

    // 继承和CTAD
    std::cout << "\n4. 继承和CTAD：" << std::endl;
    Derived d1(100);  // 自动推导为 Derived<int>
    std::cout << "Derived value: " << d1.value << std::endl;

    Derived d2("CTAD with inheritance");  // 自动推导为 Derived<const char*>
    std::cout << "Derived value: " << d2.value << std::endl;

    return 0;
}