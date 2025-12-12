#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <stdexcept>

// 1. 基本的std::optional用法
void basic_optional_usage() {
    std::cout << "1. 基本的std::optional用法：" << std::endl;
    
    // 创建一个空的optional
    std::optional<int> empty_opt;
    std::optional<std::string> empty_string_opt;
    
    // 创建包含值的optional
    std::optional<int> int_opt(42);
    std::optional<std::string> string_opt("Hello, Optional!");
    
    // 检查optional是否包含值
    std::cout << "empty_opt 包含值: " << (empty_opt.has_value() ? "是" : "否") << std::endl;
    std::cout << "int_opt 包含值: " << (int_opt.has_value() ? "是" : "否") << std::endl;
    
    // 检查optional是否包含值（另一种方式）
    if (string_opt) {
        std::cout << "string_opt 包含值: " << string_opt.value() << std::endl;
    }
}

// 2. std::optional的创建方法
void optional_creation_methods() {
    std::cout << "\n2. std::optional的创建方法：" << std::endl;
    
    // 直接构造
    std::optional<int> opt1(100);
    
    // 使用std::in_place构造（避免额外的拷贝/移动）
    std::optional<std::string> opt2(std::in_place, 10, 'A');  // 创建包含"AAAAAAAAAA"的optional
    
    // 使用std::make_optional
    auto opt3 = std::make_optional(3.14);
    auto opt4 = std::make_optional<std::vector<int>>({1, 2, 3, 4, 5});
    
    // 创建空optional
    auto opt5 = std::optional<int>{};
    auto opt6 = std::make_optional<std::string>();
    
    std::cout << "opt1: " << opt1.value() << std::endl;
    std::cout << "opt2: " << opt2.value() << std::endl;
    std::cout << "opt3: " << opt3.value() << std::endl;
    
    std::cout << "opt4包含值: " << (opt4 ? "是" : "否") << ", 大小: " << (opt4 ? opt4->size() : 0) << std::endl;
    std::cout << "opt5包含值: " << (opt5 ? "是" : "否") << std::endl;
}

// 3. std::optional的访问方法
void optional_access_methods() {
    std::cout << "\n3. std::optional的访问方法：" << std::endl;
    
    std::optional<int> int_opt(42);
    std::optional<std::string> string_opt("Hello");
    std::optional<int> empty_opt;
    
    // 使用value()访问（无值时抛出异常）
    try {
        std::cout << "int_opt.value(): " << int_opt.value() << std::endl;
        std::cout << "empty_opt.value(): " << empty_opt.value() << std::endl;
    } catch (const std::bad_optional_access& e) {
        std::cout << "访问空optional时抛出异常: " << e.what() << std::endl;
    }
    
    // 使用value_or()访问（无值时返回默认值）
    std::cout << "int_opt.value_or(0): " << int_opt.value_or(0) << std::endl;
    std::cout << "empty_opt.value_or(0): " << empty_opt.value_or(0) << std::endl;
    
    // 使用operator->和operator*访问（注意：无值时行为未定义）
    if (string_opt) {
        std::cout << "string_opt->size(): " << string_opt->size() << std::endl;
        std::cout << "*string_opt: " << *string_opt << std::endl;
    }
}

// 4. std::optional与条件语句结合使用
void optional_with_conditionals() {
    std::cout << "\n4. std::optional与条件语句结合使用：" << std::endl;
    
    auto get_optional_value = [](bool has_value) -> std::optional<int> {
        if (has_value) {
            return 42;
        }
        return std::nullopt;  // 返回空optional
    };
    
    // if语句
    auto opt1 = get_optional_value(true);
    if (opt1) {
        std::cout << "opt1 包含值: " << *opt1 << std::endl;
    } else {
        std::cout << "opt1 为空" << std::endl;
    }
    
    // if-else语句
    auto opt2 = get_optional_value(false);
    if (opt2) {
        std::cout << "opt2 包含值: " << *opt2 << std::endl;
    } else {
        std::cout << "opt2 为空" << std::endl;
    }
    
    // 三元运算符
    auto opt3 = get_optional_value(true);
    int value = opt3 ? *opt3 : -1;
    std::cout << "三元运算符结果: " << value << std::endl;
}

// 5. std::optional与函数返回值
std::optional<int> find_value(const std::vector<int>& vec, int target) {
    auto it = std::find(vec.begin(), vec.end(), target);
    if (it != vec.end()) {
        return *it;
    }
    return std::nullopt;
}

// 6. std::optional与异常处理
std::optional<double> safe_divide(double numerator, double denominator) {
    if (denominator == 0.0) {
        return std::nullopt;
    }
    return numerator / denominator;
}

// 7. std::optional与STL算法
void optional_with_stl_algorithms() {
    std::cout << "\n7. std::optional与STL算法：" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // 使用std::find_if查找第一个偶数
    auto find_first_even = [](const std::vector<int>& vec) -> std::optional<int> {
        auto it = std::find_if(vec.begin(), vec.end(), [](int num) { return num % 2 == 0; });
        return it != vec.end() ? std::optional<int>(*it) : std::nullopt;
    };
    
    auto first_even = find_first_even(numbers);
    if (first_even) {
        std::cout << "第一个偶数: " << *first_even << std::endl;
    }
    
    // 计算平均值，如果向量为空返回std::nullopt
    auto calculate_average = [](const std::vector<int>& vec) -> std::optional<double> {
        if (vec.empty()) {
            return std::nullopt;
        }
        double sum = std::accumulate(vec.begin(), vec.end(), 0.0);
        return sum / vec.size();
    };
    
    auto avg = calculate_average(numbers);
    if (avg) {
        std::cout << "平均值: " << *avg << std::endl;
    }
    
    // 空向量的情况
    std::vector<int> empty_vec;
    auto empty_avg = calculate_average(empty_vec);
    if (!empty_avg) {
        std::cout << "空向量无法计算平均值" << std::endl;
    }
}

// 8. std::optional与自定义类型
class Person {
private:
    std::string name;
    int age;
public:
    Person(const std::string& n, int a) : name(n), age(a) {}
    
    void greet() const {
        std::cout << "你好，我是" << name << "，今年" << age << "岁" << std::endl;
    }
    
    std::string get_name() const { return name; }
    int get_age() const { return age; }
};

void optional_with_custom_type() {
    std::cout << "\n8. std::optional与自定义类型：" << std::endl;
    
    // 创建包含自定义类型的optional
    std::optional<Person> person_opt(std::in_place, "张三", 30);
    
    // 访问自定义类型的成员
    if (person_opt) {
        person_opt->greet();
        std::cout << "姓名: " << person_opt->get_name() << std::endl;
        std::cout << "年龄: " << person_opt->get_age() << std::endl;
    }
    
    // 使用value()方法
    Person person = person_opt.value();
    person.greet();
}

// 9. std::optional的移动语义
void optional_move_semantics() {
    std::cout << "\n9. std::optional的移动语义：" << std::endl;
    
    // 创建一个包含大字符串的optional
    std::optional<std::string> large_string_opt("Hello, this is a very long string that we want to move");
    std::cout << "原始字符串: " << *large_string_opt << std::endl;
    
    // 移动optional
    std::optional<std::string> moved_opt = std::move(large_string_opt);
    
    std::cout << "移动后 - moved_opt: " << *moved_opt << std::endl;
    std::cout << "移动后 - large_string_opt包含值: " << (large_string_opt ? "是" : "否") << std::endl;
    
    // 移动optional中的值
    std::string moved_string = std::move(*moved_opt);
    std::cout << "移动optional中的值到string: " << moved_string << std::endl;
    std::cout << "移动后 - moved_opt包含值: " << (moved_opt ? "是" : "否") << std::endl;
}

// 10. 重置和交换optional
void optional_reset_swap() {
    std::cout << "\n10. 重置和交换optional：" << std::endl;
    
    std::optional<int> opt1(42);
    std::optional<int> opt2(100);
    
    std::cout << "重置前 - opt1: " << *opt1 << ", opt2: " << *opt2 << std::endl;
    
    // 重置optional
    opt1.reset();
    std::cout << "重置后 - opt1包含值: " << (opt1 ? "是" : "否") << std::endl;
    
    // 交换optional
    opt1 = 50;
    opt1.swap(opt2);
    std::cout << "交换后 - opt1: " << *opt1 << ", opt2: " << *opt2 << std::endl;
}

int main() {
    basic_optional_usage();
    optional_creation_methods();
    optional_access_methods();
    optional_with_conditionals();
    
    std::cout << "\n5. std::optional与函数返回值：" << std::endl;
    std::vector<int> numbers = {1, 3, 5, 7, 9};
    auto found = find_value(numbers, 5);
    if (found) {
        std::cout << "找到值: " << *found << std::endl;
    } else {
        std::cout << "未找到值" << std::endl;
    }
    
    // 未找到的情况
    auto not_found = find_value(numbers, 2);
    if (!not_found) {
        std::cout << "未找到值2" << std::endl;
    }
    
    std::cout << "\n6. std::optional与异常处理：" << std::endl;
    auto result1 = safe_divide(10.0, 2.0);
    auto result2 = safe_divide(10.0, 0.0);
    
    if (result1) {
        std::cout << "10.0 / 2.0 = " << *result1 << std::endl;
    }
    
    if (!result2) {
        std::cout << "10.0 / 0.0 是无效的除法操作" << std::endl;
    }
    
    optional_with_stl_algorithms();
    optional_with_custom_type();
    optional_move_semantics();
    optional_reset_swap();
    
    return 0;
}