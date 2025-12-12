#include <iostream>
#include <string>
#include <variant>
#include <vector>
#include <optional>
#include <functional>
#include <memory>
#include <stdexcept>

// 1. 基本的std::variant用法
void basic_variant_usage() {
    std::cout << "1. 基本的std::variant用法：" << std::endl;
    
    // 创建variant，可以存储int、double或string类型
    std::variant<int, double, std::string> var;
    
    // 默认初始化第一个类型（int）
    std::cout << "默认类型索引: " << var.index() << std::endl;
    std::cout << "默认值: " << std::get<int>(var) << std::endl;
    
    // 赋值为double类型
    var = 3.14;
    std::cout << "double类型索引: " << var.index() << std::endl;
    std::cout << "double值: " << std::get<double>(var) << std::endl;
    
    // 赋值为string类型
    var = "Hello, Variant!";
    std::cout << "string类型索引: " << var.index() << std::endl;
    std::cout << "string值: " << std::get<std::string>(var) << std::endl;
}

// 2. std::variant的创建方法
void variant_creation_methods() {
    std::cout << "\n2. std::variant的创建方法：" << std::endl;
    
    // 默认构造（初始化第一个类型）
    std::variant<int, double, std::string> var1;
    
    // 直接构造指定类型
    std::variant<int, double, std::string> var2(42);
    std::variant<int, double, std::string> var3(3.14);
    std::variant<int, double, std::string> var4("Hello");
    
    // 使用std::in_place构造
    std::variant<std::vector<int>, std::string> var5(std::in_place_index<0>, {1, 2, 3, 4, 5});
    std::variant<std::vector<int>, std::string> var6(std::in_place_type<std::string>, 10, 'A');
    
    // 使用std::make_variant (C++17不支持，这是C++20特性)
    // auto var7 = std::make_variant<int, double>(100.5);
    
    std::cout << "var2 (int): " << std::get<int>(var2) << std::endl;
    std::cout << "var3 (double): " << std::get<double>(var3) << std::endl;
    std::cout << "var4 (string): " << std::get<std::string>(var4) << std::endl;
    std::cout << "var6 (string): " << std::get<std::string>(var6) << std::endl;
}

// 3. 类型检查与访问
void variant_type_checking() {
    std::cout << "\n3. 类型检查与访问：" << std::endl;
    
    std::variant<int, double, std::string> var = 42;
    
    // 使用index()检查当前类型
    switch (var.index()) {
        case 0:  // int
            std::cout << "当前类型: int, 值: " << std::get<int>(var) << std::endl;
            break;
        case 1:  // double
            std::cout << "当前类型: double, 值: " << std::get<double>(var) << std::endl;
            break;
        case 2:  // string
            std::cout << "当前类型: string, 值: " << std::get<std::string>(var) << std::endl;
            break;
    }
    
    // 使用std::holds_alternative检查类型
    var = 3.14;
    if (std::holds_alternative<double>(var)) {
        std::cout << "var包含double类型值: " << std::get<double>(var) << std::endl;
    }
    
    // 使用std::get_if获取指针（安全访问）
    var = "Test String";
    if (auto str_ptr = std::get_if<std::string>(&var)) {
        std::cout << "通过get_if获取string: " << *str_ptr << std::endl;
    }
    
    // 错误的类型访问会抛出异常
    try {
        std::get<int>(var);  // var当前存储的是string
    } catch (const std::bad_variant_access& e) {
        std::cout << "类型访问错误: " << e.what() << std::endl;
    }
}

// 4. 使用std::visit访问variant
void visit_variant() {
    std::cout << "\n4. 使用std::visit访问variant：" << std::endl;
    
    std::variant<int, double, std::string> var;
    
    // 定义访问者函数对象
    struct Visitor {
        void operator()(int value) const {
            std::cout << "访问int: " << value << std::endl;
        }
        
        void operator()(double value) const {
            std::cout << "访问double: " << value << std::endl;
        }
        
        void operator()(const std::string& value) const {
            std::cout << "访问string: " << value << std::endl;
        }
    };
    
    // 使用访问者访问不同类型
    var = 42;
    std::visit(Visitor{}, var);
    
    var = 3.14;
    std::visit(Visitor{}, var);
    
    var = "Hello, Visit!";
    std::visit(Visitor{}, var);
    
    // 使用lambda作为访问者
    std::cout << "\n使用lambda访问者：" << std::endl;
    var = 100;
    std::visit([](auto&& arg) {
        std::cout << "Lambda访问: " << arg << " (类型: " << typeid(arg).name() << ")" << std::endl;
    }, var);
    
    // 使用constexpr访问者（返回void）
    auto constexpr_visitor = [](auto&& arg) constexpr {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, int>) {
            std::cout << "constexpr访问(int): " << arg * 2 << std::endl;
        } else if constexpr (std::is_same_v<T, double>) {
            std::cout << "constexpr访问(double): " << arg + 1.0 << std::endl;
        } else if constexpr (std::is_same_v<T, std::string>) {
            std::cout << "constexpr访问(string): " << arg + " (modified)" << std::endl;
        }
    };
    
    var = 42;
    std::visit(constexpr_visitor, var);
    
    var = 3.14;
    std::visit(constexpr_visitor, var);
}

// 5. std::variant与其他C++17特性结合
void variant_with_other_features() {
    std::cout << "\n5. std::variant与其他C++17特性结合：" << std::endl;
    
    // 与结构化绑定结合
    std::variant<std::pair<int, std::string>, std::tuple<double, int>> var;
    var = std::make_pair(42, "test");
    
    std::visit([](auto&& arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::pair<int, std::string>>) {
            auto [id, name] = arg;
            std::cout << "pair: id=" << id << ", name=" << name << std::endl;
        } else if constexpr (std::is_same_v<T, std::tuple<double, int>>) {
            auto [value, count] = arg;
            std::cout << "tuple: value=" << value << ", count=" << count << std::endl;
        }
    }, var);
    
    // 与optional结合
    std::optional<std::variant<int, std::string>> opt_var;
    opt_var = 100;
    
    if (opt_var) {
        std::visit([](auto&& arg) {
            std::cout << "optional variant value: " << arg << std::endl;
        }, *opt_var);
    }
}

// 6. std::variant的实际应用场景
void variant_practical_application() {
    std::cout << "\n6. std::variant的实际应用场景：" << std::endl;
    
    // 场景：处理不同类型的配置值
    struct ConfigValue {
        std::string name;
        std::variant<int, bool, std::string, double> value;
    };
    
    std::vector<ConfigValue> configs = {
        {"timeout", 30},
        {"enabled", true},
        {"name", "MyApp"},
        {"version", 1.23}
    };
    
    // 打印所有配置
    for (const auto& config : configs) {
        std::cout << config.name << ": ";
        std::visit([](auto&& arg) {
            std::cout << arg;
        }, config.value);
        std::cout << std::endl;
    }
    
    // 场景：处理不同类型的事件
    struct Event {
        std::string type;
        std::variant<int, double, std::string> data;
    };
    
    std::vector<Event> events = {
        {"click", 42},
        {"scroll", 100.5},
        {"message", "User clicked button"}
    };
    
    // 处理事件
    for (const auto& event : events) {
        std::cout << "Event type: " << event.type << ", data: ";
        std::visit([](auto&& arg) {
            std::cout << arg;
        }, event.data);
        std::cout << std::endl;
    }
}

// 7. 递归variant（C++17需要间接实现）
void recursive_variant() {
    std::cout << "\n7. 递归variant：" << std::endl;
    
    // 定义Node结构体
    struct Node;
    
    // 使用指针来避免循环依赖问题
    struct Node {
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        int value;
        
        Node(int v) : value(v), left(nullptr), right(nullptr) {}
    };
    
    // 简化的树类型定义
    using Tree = std::unique_ptr<Node>;
    
    // 创建一个简单的树
    auto tree = std::make_unique<Node>(10);
    
    std::cout << "递归variant创建成功" << std::endl;
}

// 8. 交换和赋值
void variant_swap_assign() {
    std::cout << "\n8. 交换和赋值：" << std::endl;
    
    std::variant<int, std::string> var1 = 42;
    std::variant<int, std::string> var2 = "Hello";
    
    std::cout << "交换前 - var1: " << std::get<int>(var1) << ", var2: " << std::get<std::string>(var2) << std::endl;
    
    // 交换variant内容
    var1.swap(var2);
    
    std::cout << "交换后 - var1: " << std::get<std::string>(var1) << ", var2: " << std::get<int>(var2) << std::endl;
    
    // 使用emplace直接在variant中构造对象
    var1.emplace<std::string>(5, 'A');  // 构造"AAAAA"
    std::cout << "emplace后 - var1: " << std::get<std::string>(var1) << std::endl;
}

int main() {
    basic_variant_usage();
    variant_creation_methods();
    variant_type_checking();
    visit_variant();
    variant_with_other_features();
    variant_practical_application();
    recursive_variant();
    variant_swap_assign();
    
    return 0;
}