#include <iostream>
#include <any>
#include <string>
#include <vector>
#include <typeinfo>
#include <stdexcept>
#include <memory>

// 1. 基本用法示例
void basicUsage() {
    std::cout << "=== 1. std::any 基本用法 ===\n";
    
    // 创建空的 any
    std::any empty;
    std::cout << "空 any 的状态: " << (empty.has_value() ? "有值" : "无值") << std::endl;
    
    // 存储不同类型的值
    std::any intValue = 42;
    std::any strValue = std::string("Hello, std::any!");
    std::any doubleValue = 3.14159;
    
    // 检查是否有值
    std::cout << "intValue 有值: " << (intValue.has_value() ? "是" : "否") << std::endl;
    std::cout << "empty 有值: " << (empty.has_value() ? "是" : "否") << std::endl;
    
    // 获取类型信息
    std::cout << "intValue 的类型: " << intValue.type().name() << std::endl;
    std::cout << "strValue 的类型: " << strValue.type().name() << std::endl;
    
    std::cout << std::endl;
}

// 2. 值的访问示例
void valueAccess() {
    std::cout << "=== 2. std::any 值的访问 ===\n";
    
    std::any value = 100;
    
    // 使用 std::any_cast 安全获取值
    try {
        int intVal = std::any_cast<int>(value);
        std::cout << "成功获取 int 值: " << intVal << std::endl;
        
        // 错误的类型转换将抛出异常
        std::string strVal = std::any_cast<std::string>(value);
        std::cout << "成功获取 string 值: " << strVal << std::endl;
    } catch (const std::bad_any_cast& e) {
        std::cout << "类型转换异常: " << e.what() << std::endl;
    }
    
    // 使用 std::any_cast 获取指针版本（不会抛出异常）
    int* intPtr = std::any_cast<int>(&value);
    if (intPtr) {
        std::cout << "通过指针获取 int 值: " << *intPtr << std::endl;
    }
    
    std::string* strPtr = std::any_cast<std::string>(&value);
    if (strPtr) {
        std::cout << "通过指针获取 string 值: " << *strPtr << std::endl;
    } else {
        std::cout << "无法获取 string 值的指针" << std::endl;
    }
    
    std::cout << std::endl;
}

// 3. 重置和类型更改
void resetAndTypeChange() {
    std::cout << "=== 3. std::any 重置和类型更改 ===\n";
    
    std::any value = 123;
    std::cout << "初始值类型: " << value.type().name() << ", 值: " << std::any_cast<int>(value) << std::endl;
    
    // 更改存储的类型
    value = 3.14;
    std::cout << "更改后类型: " << value.type().name() << ", 值: " << std::any_cast<double>(value) << std::endl;
    
    value = std::string("类型再次更改");
    std::cout << "再次更改类型: " << value.type().name() << ", 值: " << std::any_cast<std::string>(value) << std::endl;
    
    // 重置为空
    value.reset();
    std::cout << "重置后是否有值: " << (value.has_value() ? "是" : "否") << std::endl;
    
    // 使用 = nullptr 也可以重置
    value = 555;
    std::cout << "重置前是否有值: " << (value.has_value() ? "是" : "否") << std::endl;
    value = nullptr;
    std::cout << "使用 nullptr 重置后: " << (value.has_value() ? "是" : "否") << std::endl;
    
    std::cout << std::endl;
}

// 4. 存储自定义类型
class Person {
public:
    Person(std::string name, int age) : name_(std::move(name)), age_(age) {}
    
    void introduce() const {
        std::cout << "我叫 " << name_ << ", 今年 " << age_ << " 岁。" << std::endl;
    }
    
    std::string getName() const { return name_; }
    int getAge() const { return age_; }
    
private:
    std::string name_;
    int age_;
};

void customType() {
    std::cout << "=== 4. std::any 存储自定义类型 ===\n";
    
    // 存储自定义类对象
    Person alice("Alice", 30);
    std::any personAny = alice;
    
    // 获取并使用自定义类型
    try {
        Person& p = std::any_cast<Person&>(personAny);
        p.introduce();
        std::cout << "姓名: " << p.getName() << ", 年龄: " << p.getAge() << std::endl;
    } catch (const std::bad_any_cast& e) {
        std::cout << "类型转换失败: " << e.what() << std::endl;
    }
    
    // 存储自定义类型的指针
    std::any personPtrAny = std::make_shared<Person>("Bob", 25);
    try {
        auto pPtr = std::any_cast<std::shared_ptr<Person>>(personPtrAny);
        pPtr->introduce();
    } catch (const std::bad_any_cast& e) {
        std::cout << "指针类型转换失败: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
}

// 5. 在容器中使用 std::any
void containerUsage() {
    std::cout << "=== 5. 在容器中使用 std::any ===\n";
    
    // 创建存储任意类型的容器
    std::vector<std::any> heterogeneousData;
    
    // 添加不同类型的数据
    heterogeneousData.push_back(42);
    heterogeneousData.push_back(3.14);
    heterogeneousData.push_back(std::string("字符串"));
    heterogeneousData.push_back(Person("Charlie", 35));
    heterogeneousData.push_back(true);
    
    // 遍历并处理容器中的数据
    for (size_t i = 0; i < heterogeneousData.size(); ++i) {
        const auto& item = heterogeneousData[i];
        std::cout << "索引 " << i << ": 类型 = " << item.type().name();
        
        // 根据类型处理不同的数据
        if (item.type() == typeid(int)) {
            std::cout << ", 值 = " << std::any_cast<int>(item) << std::endl;
        } else if (item.type() == typeid(double)) {
            std::cout << ", 值 = " << std::any_cast<double>(item) << std::endl;
        } else if (item.type() == typeid(std::string)) {
            std::cout << ", 值 = " << std::any_cast<std::string>(item) << std::endl;
        } else if (item.type() == typeid(Person)) {
            const auto& person = std::any_cast<Person>(item);
            std::cout << ", 值 = Person{" << person.getName() << ", " << person.getAge() << "}" << std::endl;
        } else if (item.type() == typeid(bool)) {
            std::cout << ", 值 = " << (std::any_cast<bool>(item) ? "true" : "false") << std::endl;
        } else {
            std::cout << ", 值 = [未知类型]" << std::endl;
        }
    }
    
    std::cout << std::endl;
}

// 6. 与 std::optional 和 std::variant 的比较
void compareWithOtherTypes() {
    std::cout << "=== 6. std::any 与其他类型的比较 ===\n";
    
    /*
     * std::any vs std::optional vs std::variant
     * 
     * - std::optional<T>: 表示可能存在或不存在的 T 类型值
     * - std::variant<T1, T2, ...>: 表示可能是指定类型列表中的一种类型值
     * - std::any: 表示可以是任何类型的值（类型擦除）
     */
    
    std::cout << "std::optional<int>: 只能存储 int 或无值\n";
    std::cout << "std::variant<int, double, std::string>: 只能存储指定列表中的类型\n";
    std::cout << "std::any: 可以存储任何可复制构造类型的值\n";
    
    std::cout << "\n注意: std::any 提供了最大的灵活性，但使用时需要注意类型安全和性能开销。\n";
    
    std::cout << std::endl;
}

// 7. 性能考虑和最佳实践
void performanceAndBestPractices() {
    std::cout << "=== 7. 性能考虑和最佳实践 ===\n";
    
    std::cout << "最佳实践：\n";
    std::cout << "1. 避免过度使用 std::any，仅在确实需要存储任意类型时使用\n";
    std::cout << "2. 使用前始终检查类型（通过 type() 或使用安全的 any_cast）\n";
    std::cout << "3. 优先使用 any_cast 的指针版本进行非抛出式检查\n";
    std::cout << "4. 注意 std::any 会进行值拷贝（除非存储引用或移动语义）\n";
    std::cout << "5. 避免在性能敏感的代码中频繁使用 std::any\n";
    
    std::cout << std::endl;
}

int main() {
    std::cout << "C++17 std::any 特性演示\n";
    std::cout << "==================================\n\n";
    
    basicUsage();
    valueAccess();
    resetAndTypeChange();
    customType();
    containerUsage();
    compareWithOtherTypes();
    performanceAndBestPractices();
    
    std::cout << "演示结束！\n";
    return 0;
}