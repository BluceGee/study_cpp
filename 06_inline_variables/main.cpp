#include <iostream>
#include <string>
#include <vector>

// 1. 普通内联变量
// 在C++17之前，不能在头文件中定义非const变量，否则会导致多重定义错误
// C++17引入内联变量解决了这个问题
inline int global_counter = 0;
inline std::string global_name = "Default";

// 2. 内联常量
// const变量默认是内部链接的，但inline const变量可以在多个文件中共享
inline const double PI = 3.141592653589793;
inline constexpr int MAX_SIZE = 1024;

// 3. 内联模板变量
template <typename T>
inline T default_value{};  // 每个实例化类型都有自己的默认值

// 4. 类中的内联静态成员变量
class MyClass {
public:
    // 在C++17之前，静态成员变量必须在.cpp文件中定义
    // C++17允许直接在类中内联定义静态成员变量
    inline static int static_count = 0;
    inline static std::string static_name = "MyClass";
    inline static constexpr int MAX_INSTANCES = 100;

    MyClass() {
        static_count++;
    }

    ~MyClass() {
        static_count--;
    }
};

// 5. 内联变量与命名空间
namespace MyNamespace {
    inline int namespace_var = 42;
    inline std::vector<int> namespace_vec = {1, 2, 3, 4, 5};
}

// 6. 使用内联变量的函数
void increment_counter() {
    global_counter++;
}

double calculate_circle_area(double radius) {
    return PI * radius * radius;
}

template <typename T>
void print_default_value() {
    std::cout << "Default value for " << typeid(T).name() << ": " << default_value<T> << std::endl;
}

int main() {
    std::cout << "1. 普通内联变量：" << std::endl;
    std::cout << "Global counter: " << global_counter << std::endl;
    increment_counter();
    std::cout << "After increment: " << global_counter << std::endl;
    
    global_name = "Updated";
    std::cout << "Global name: " << global_name << std::endl;

    std::cout << "\n2. 内联常量：" << std::endl;
    std::cout << "PI: " << PI << std::endl;
    std::cout << "MAX_SIZE: " << MAX_SIZE << std::endl;
    std::cout << "Circle area with radius 5: " << calculate_circle_area(5) << std::endl;

    std::cout << "\n3. 内联模板变量：" << std::endl;
    print_default_value<int>();
    print_default_value<double>();
    print_default_value<bool>();
    
    // 修改默认值
    default_value<int> = 42;
    default_value<double> = 3.14;
    default_value<bool> = true;
    
    print_default_value<int>();
    print_default_value<double>();
    print_default_value<bool>();

    std::cout << "\n4. 类中的内联静态成员变量：" << std::endl;
    std::cout << "Static count (before creating instances): " << MyClass::static_count << std::endl;
    std::cout << "Static name: " << MyClass::static_name << std::endl;
    std::cout << "MAX_INSTANCES: " << MyClass::MAX_INSTANCES << std::endl;
    
    MyClass obj1, obj2, obj3;
    std::cout << "Static count (after creating 3 instances): " << MyClass::static_count << std::endl;
    
    { 
        MyClass obj4;
        std::cout << "Static count (inside scope): " << MyClass::static_count << std::endl;
    }
    
    std::cout << "Static count (outside scope): " << MyClass::static_count << std::endl;

    std::cout << "\n5. 命名空间中的内联变量：" << std::endl;
    std::cout << "Namespace var: " << MyNamespace::namespace_var << std::endl;
    std::cout << "Namespace vec: ";
    for (int num : MyNamespace::namespace_vec) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    return 0;
}