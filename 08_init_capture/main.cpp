#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <functional>
#include <numeric>

// 1. 基本的初始化捕获
void basic_init_capture() {
    std::cout << "1. 基本的初始化捕获：" << std::endl;
    
    int x = 10;
    int y = 20;
    
    // C++17之前的方式：需要在外部创建临时变量
    int sum_xy = x + y;
    auto add_lambda_old = [sum_xy]() {
        return sum_xy;
    };
    
    // C++17初始化捕获：直接在捕获列表中初始化
    auto add_lambda_new = [sum = x + y]() {
        return sum;
    };
    
    std::cout << "旧方式结果: " << add_lambda_old() << std::endl;
    std::cout << "新方式结果: " << add_lambda_new() << std::endl;
}

// 2. 移动语义与初始化捕获
void move_semantics_capture() {
    std::cout << "\n2. 移动语义与初始化捕获：" << std::endl;
    
    // 创建一个大的字符串
    std::string large_string("Hello, this is a very long string that we want to move into the lambda");
    std::cout << "原始字符串地址: " << &large_string << std::endl;
    
    // 使用移动捕获将资源转移到lambda中
    auto lambda_with_move = [str = std::move(large_string)]() {
        std::cout << "Lambda中的字符串: " << str << std::endl;
        std::cout << "Lambda中字符串地址: " << &str << std::endl;
    };
    
    // 调用lambda
    lambda_with_move();
    
    // 原始字符串现在应该是空的
    std::cout << "移动后原始字符串长度: " << large_string.length() << std::endl;
}

// 3. 捕获表达式结果
void capture_expression_result() {
    std::cout << "\n3. 捕获表达式结果：" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    
    // 捕获向量的大小和总和
    auto process_vector = [size = numbers.size(), sum = std::accumulate(numbers.begin(), numbers.end(), 0)]() {
        std::cout << "向量大小: " << size << std::endl;
        std::cout << "向量总和: " << sum << std::endl;
        std::cout << "平均值: " << static_cast<double>(sum) / size << std::endl;
    };
    
    process_vector();
    
    // 修改原始向量不会影响lambda中的捕获值
    numbers.push_back(6);
    process_vector();
}

// 4. 与结构化绑定结合使用
void structured_bindings_capture() {
    std::cout << "\n4. 与结构化绑定结合使用：" << std::endl;
    
    std::pair<int, std::string> person = {25, "John Doe"};
    
    // 结构化绑定与初始化捕获结合
    auto print_person = [person = person]() {
        auto [age, name] = person;
        std::cout << "姓名: " << name << ", 年龄: " << age << std::endl;
    };
    
    print_person();
    
    // 直接在捕获列表中使用结构化绑定
    auto print_person_direct = [age = person.first, name = person.second]() {
        std::cout << "直接捕获 - 姓名: " << name << ", 年龄: " << age << std::endl;
    };
    
    print_person_direct();
}

// 5. 捕获this指针和成员变量
class MyClass {
private:
    int value = 42;
    std::string name = "MyClass";
public:
    void demonstrate_capture() {
        std::cout << "\n5. 捕获this指针和成员变量：" << std::endl;
        
        // C++17之前：捕获this指针
        auto lambda_this = [this]() {
            std::cout << "通过this捕获 - value: " << value << ", name: " << name << std::endl;
        };
        
        // C++17：捕获成员变量的副本
        auto lambda_copy = [value = this->value, name = this->name]() {
            std::cout << "捕获副本 - value: " << value << ", name: " << name << std::endl;
        };
        
        // C++17：捕获成员变量的引用
        auto lambda_ref = [&value = this->value, &name = this->name]() {
            value = 100;  // 修改会影响原始对象
            name = "ModifiedClass";  // 修改会影响原始对象
            std::cout << "捕获引用 - value: " << value << ", name: " << name << std::endl;
        };
        
        lambda_this();
        lambda_copy();
        lambda_ref();
        
        // 检查原始对象是否被修改
        std::cout << "原始对象 - value: " << value << ", name: " << name << std::endl;
    }
};

// 6. 初始化捕获与智能指针
void smart_ptr_capture() {
    std::cout << "\n6. 初始化捕获与智能指针：" << std::endl;
    
    // 创建一个unique_ptr
    auto unique_ptr = std::make_unique<int>(100);
    
    // 注意：unique_ptr不能被复制，只能被移动
    auto lambda_unique = [ptr = std::move(unique_ptr)]() {
        std::cout << "unique_ptr中的值: " << *ptr << std::endl;
    };
    
    // 调用lambda
    lambda_unique();
    
    // 原始unique_ptr现在为空
    std::cout << "移动后原始unique_ptr是否为空: " << (unique_ptr == nullptr ? "是" : "否") << std::endl;
    
    // 使用shared_ptr
    auto shared_ptr1 = std::make_shared<std::string>("Shared Pointer Example");
    auto shared_ptr2 = shared_ptr1;
    
    std::cout << "原始shared_ptr引用计数: " << shared_ptr1.use_count() << std::endl;
    
    auto lambda_shared = [ptr = shared_ptr1]() {
        std::cout << "lambda中shared_ptr的值: " << *ptr << std::endl;
        std::cout << "lambda中shared_ptr引用计数: " << ptr.use_count() << std::endl;
    };
    
    lambda_shared();
    std::cout << "调用后shared_ptr引用计数: " << shared_ptr1.use_count() << std::endl;
}

// 7. 复杂的初始化捕获场景
void complex_capture_scenarios() {
    std::cout << "\n7. 复杂的初始化捕获场景：" << std::endl;
    
    // 场景1: 捕获并转换数据类型
    double pi = 3.14159;
    int radius = 5;
    
    auto area_calculator = [area = static_cast<int>(pi * radius * radius)]() {
        return area;
    };
    
    std::cout << "圆的面积(整数): " << area_calculator() << std::endl;
    
    // 场景2: 捕获lambda表达式
    auto multiplier = [factor = 2]() {
        return [factor](int x) { return x * factor; };
    };
    
    auto double_func = multiplier();
    std::cout << "2 * 10 = " << double_func(10) << std::endl;
    
    // 场景3: 捕获并初始化容器
    auto vector_processor = [vec = std::vector<int>{1, 2, 3, 4, 5}]() {
        std::cout << "容器元素: ";
        for (int num : vec) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        
        return std::accumulate(vec.begin(), vec.end(), 0);
    };
    
    std::cout << "容器总和: " << vector_processor() << std::endl;
    
    // 场景4: 带参数的lambda与初始化捕获
    auto create_adder = [base = 100](int x) {
        return x + base;
    };
    
    std::cout << "100 + 50 = " << create_adder(50) << std::endl;
}

int main() {
    basic_init_capture();
    move_semantics_capture();
    capture_expression_result();
    structured_bindings_capture();
    
    MyClass obj;
    obj.demonstrate_capture();
    
    smart_ptr_capture();
    complex_capture_scenarios();
    
    return 0;
}