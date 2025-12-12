#include <iostream>
#include <functional>
#include <tuple>
#include <string>
#include <vector>
#include <algorithm>

// 1. 基本的std::invoke使用示例
void basic_invoke_example() {
    std::cout << "\n1. 基本的std::invoke使用示例\n";
    std::cout << "------------------------------\n";
    
    // 普通函数
    auto add = [](int a, int b) { return a + b; };
    int result = std::invoke(add, 10, 20);
    std::cout << "调用lambda表达式: 10 + 20 = " << result << std::endl;
}

// 普通函数用于演示
int multiply(int a, int b) {
    return a * b;
}

// 结构体用于演示成员函数和数据成员
struct Calculator {
    int base; // 数据成员
    
    Calculator(int b) : base(b) {}
    
    // 成员函数
    int add(int x) const {
        return base + x;
    }
    
    // 静态成员函数
    static int subtract(int x, int y) {
        return x - y;
    }
};

// 函数对象
struct Adder {
    int operator()(int a, int b) const {
        return a + b;
    }
};

// 2. 调用普通函数
void invoke_regular_function() {
    std::cout << "\n2. 调用普通函数\n";
    std::cout << "------------------------------\n";
    
    int result = std::invoke(multiply, 5, 6);
    std::cout << "调用普通函数multiply(5, 6) = " << result << std::endl;
}

// 3. 调用成员函数
void invoke_member_function() {
    std::cout << "\n3. 调用成员函数\n";
    std::cout << "------------------------------\n";
    
    Calculator calc(100);
    int result = std::invoke(&Calculator::add, calc, 25);
    std::cout << "调用成员函数calc.add(25) = " << result << std::endl;
}

// 4. 调用静态成员函数
void invoke_static_member_function() {
    std::cout << "\n4. 调用静态成员函数\n";
    std::cout << "------------------------------\n";
    
    int result = std::invoke(&Calculator::subtract, 100, 30);
    std::cout << "调用静态成员函数Calculator::subtract(100, 30) = " << result << std::endl;
}

// 5. 调用函数对象
void invoke_function_object() {
    std::cout << "\n5. 调用函数对象\n";
    std::cout << "------------------------------\n";
    
    Adder adder;
    int result = std::invoke(adder, 15, 25);
    std::cout << "调用函数对象adder(15, 25) = " << result << std::endl;
}

// 6. 调用lambda表达式
void invoke_lambda() {
    std::cout << "\n6. 调用lambda表达式\n";
    std::cout << "------------------------------\n";
    
    auto multiply_lambda = [](int a, int b) { return a * b; };
    int result = std::invoke(multiply_lambda, 7, 8);
    std::cout << "调用lambda表达式multiply_lambda(7, 8) = " << result << std::endl;
}

// 7. 访问数据成员
void access_data_member() {
    std::cout << "\n7. 访问数据成员\n";
    std::cout << "------------------------------\n";
    
    Calculator calc(50);
    int base_value = std::invoke(&Calculator::base, calc);
    std::cout << "访问数据成员calc.base = " << base_value << std::endl;
}

// 8. std::apply的基本使用
void basic_apply_example() {
    std::cout << "\n8. std::apply的基本使用\n";
    std::cout << "------------------------------\n";
    
    // 创建一个元组
    auto tuple = std::make_tuple(10, 20, 30);
    
    // 使用std::apply将元组展开为参数
    auto sum = std::apply([](int a, int b, int c) { return a + b + c; }, tuple);
    std::cout << "使用std::apply计算元组(10, 20, 30)的和: " << sum << std::endl;
}

// 用于演示的函数
std::string concatenate(const std::string& a, const std::string& b, const std::string& c) {
    return a + " " + b + " " + c;
}

// 9. 使用std::apply调用普通函数
void apply_regular_function() {
    std::cout << "\n9. 使用std::apply调用普通函数\n";
    std::cout << "------------------------------\n";
    
    auto tuple = std::make_tuple("Hello", "C++", "17");
    std::string result = std::apply(concatenate, tuple);
    std::cout << "使用std::apply调用concatenate函数: " << result << std::endl;
}

// 10. 使用std::apply调用成员函数
void apply_member_function() {
    std::cout << "\n10. 使用std::apply调用成员函数\n";
    std::cout << "------------------------------\n";
    
    Calculator calc(100);
    auto tuple = std::make_tuple(&Calculator::add, &calc, 50);
    int result = std::apply([](auto&&... args) { return std::invoke(args...); }, tuple);
    std::cout << "使用std::apply调用成员函数: " << result << std::endl;
}

// 11. 使用std::apply调用lambda表达式
void apply_lambda() {
    std::cout << "\n11. 使用std::apply调用lambda表达式\n";
    std::cout << "------------------------------\n";
    
    auto tuple = std::make_tuple(5, 3);
    auto max_value = std::apply([](int a, int b) { return a > b ? a : b; }, tuple);
    std::cout << "使用std::apply调用lambda求最大值: " << max_value << std::endl;
}

// 12. 实际应用示例：批量处理数据
void practical_application() {
    std::cout << "\n12. 实际应用示例：批量处理数据\n";
    std::cout << "------------------------------\n";
    
    // 创建一个学生结构体
    struct Student {
        std::string name;
        int math; 
        int english;
        int science;
        
        double calculate_average() const {
            return (math + english + science) / 3.0;
        }
    };
    
    // 创建学生数据
    std::vector<Student> students = {
        {"Alice", 90, 85, 95},
        {"Bob", 75, 80, 85},
        {"Charlie", 95, 92, 98}
    };
    
    // 使用std::invoke计算所有学生的平均分
    std::cout << "学生平均分:\n";
    for (const auto& student : students) {
        double avg = std::invoke(&Student::calculate_average, student);
        std::cout << student.name << ": " << avg << std::endl;
    }
    
    // 使用std::apply批量创建学生对象
    auto student_tuple = std::make_tuple("David", 88, 90, 92);
    auto david = std::apply([](const std::string& name, int math, int english, int science) {
        return Student{name, math, english, science};
    }, student_tuple);
    
    std::cout << "\n使用std::apply创建的新学生:\n";
    std::cout << david.name << ": " << david.calculate_average() << std::endl;
}

// 13. 与其他C++17特性结合使用
void combine_with_other_features() {
    std::cout << "\n13. 与其他C++17特性结合使用\n";
    std::cout << "------------------------------\n";
    
    // 结合结构化绑定和std::apply
    auto tuple = std::make_tuple(1, 2, 3);
    std::apply([](auto&&... args) {
        auto [a, b, c] = std::forward_as_tuple(args...);
        std::cout << "结构化绑定: a = " << a << ", b = " << b << ", c = " << c << std::endl;
    }, tuple);
    
    // 结合折叠表达式和std::apply
    auto sum_tuple = std::make_tuple(1, 2, 3, 4, 5);
    auto sum = std::apply([](auto&&... args) { return (args + ...); }, sum_tuple);
    std::cout << "折叠表达式求和: " << sum << std::endl;
}

int main() {
    std::cout << "C++17 std::invoke 和 std::apply 示例\n";
    std::cout << "====================================\n";
    
    // 调用所有示例函数
    basic_invoke_example();
    invoke_regular_function();
    invoke_member_function();
    invoke_static_member_function();
    invoke_function_object();
    invoke_lambda();
    access_data_member();
    basic_apply_example();
    apply_regular_function();
    apply_member_function();
    apply_lambda();
    practical_application();
    combine_with_other_features();
    
    std::cout << "\n====================================\n";
    std::cout << "所有示例演示完成！\n";
    
    return 0;
}