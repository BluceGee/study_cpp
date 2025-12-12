#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <chrono>

// 1. 基本用法示例
void basicUsage() {
    std::cout << "=== 1. std::string_view 基本用法 ===\n";
    
    // 从字符串字面量创建
    std::string_view literalView = "Hello, string_view!";
    std::cout << "字符串字面量视图: " << literalView << std::endl;
    
    // 从 std::string 创建
    std::string str = "这是一个 std::string 对象";
    std::string_view strView = str;
    std::cout << "std::string 视图: " << strView << std::endl;
    
    // 从 C 风格字符串创建
    const char* cstr = "C 风格字符串";
    std::string_view cstrView(cstr);
    std::cout << "C 风格字符串视图: " << cstrView << std::endl;
    
    // 创建子视图
    std::string_view subView = literalView.substr(7, 11); // 从位置7开始，长度11
    std::cout << "子视图: " << subView << std::endl;
    
    // 查看基本属性
    std::cout << "literalView 的长度: " << literalView.length() << std::endl;
    std::cout << "literalView 是否为空: " << (literalView.empty() ? "是" : "否") << std::endl;
    std::cout << "literalView 的第一个字符: " << literalView.front() << std::endl;
    std::cout << "literalView 的最后一个字符: " << literalView.back() << std::endl;
    
    std::cout << std::endl;
}

// 2. 与 std::string 的交互
void interactionWithString() {
    std::cout << "=== 2. std::string_view 与 std::string 的交互 ===\n";
    
    std::string str = "Hello, World!";
    std::string_view view = str;
    
    std::cout << "原始字符串: " << str << std::endl;
    std::cout << "string_view: " << view << std::endl;
    
    // 修改原始字符串会影响视图
    str[7] = 'C';
    std::cout << "修改原始字符串后: " << str << std::endl;
    std::cout << "视图也会变化: " << view << std::endl;
    
    // 从视图创建 std::string
    std::string newStr(view);
    std::cout << "从视图创建的新字符串: " << newStr << std::endl;
    
    // 比较视图和字符串
    std::cout << "视图与原字符串比较: " << (view == str ? "相等" : "不相等") << std::endl;
    std::cout << "视图与字符串字面量比较: " << (view == "Hello, Corld!" ? "相等" : "不相等") << std::endl;
    
    // 使用 std::string_view 作为参数
    auto printLength = [](std::string_view sv) {
        std::cout << "长度: " << sv.length() << std::endl;
    };
    
    printLength(str);      // 传递 std::string
    printLength(view);     // 传递 std::string_view
    printLength("直接传递字面量"); // 传递字符串字面量
    
    std::cout << std::endl;
}

// 3. 字符串操作方法
void stringOperations() {
    std::cout << "=== 3. std::string_view 字符串操作方法 ===\n";
    
    std::string_view sv = "abcdefghijklmnopqrstuvwxyz";
    
    std::cout << "原始视图: " << sv << std::endl;
    
    // 查找字符
    size_t pos = sv.find('j');
    if (pos != std::string_view::npos) {
        std::cout << "字符 'j' 的位置: " << pos << std::endl;
    }
    
    // 查找子字符串
    pos = sv.find("klm");
    if (pos != std::string_view::npos) {
        std::cout << "子字符串 'klm' 的位置: " << pos << std::endl;
    }
    
    // 从末尾查找
    pos = sv.rfind('z');
    if (pos != std::string_view::npos) {
        std::cout << "从末尾查找 'z' 的位置: " << pos << std::endl;
    }
    
    // 查看子字符串
    std::cout << "位置3开始的子字符串: " << sv.substr(3) << std::endl;
    std::cout << "位置3开始，长度5的子字符串: " << sv.substr(3, 5) << std::endl;
    
    // 移除前缀和后缀
    std::string_view trimmed = sv;
    trimmed.remove_prefix(5);
    trimmed.remove_suffix(10);
    std::cout << "移除前缀5个和后缀10个字符后: " << trimmed << std::endl;
    
    // 比较操作
    std::string_view sv1 = "apple";
    std::string_view sv2 = "banana";
    std::string_view sv3 = "apple";
    
    std::cout << "sv1 (apple) 与 sv2 (banana) 比较: " << (sv1 < sv2 ? "小于" : "大于等于") << std::endl;
    std::cout << "sv1 (apple) 与 sv3 (apple) 比较: " << (sv1 == sv3 ? "相等" : "不相等") << std::endl;
    
    std::cout << std::endl;
}

// 4. 性能优势展示
void performanceDemo() {
    std::cout << "=== 4. std::string_view 性能优势展示 ===\n";
    
    // 创建一个很长的字符串
    std::string longString(1000000, 'a');
    longString += "xyz";
    longString += std::string(1000000, 'b');
    
    // 测试 std::string::substr（会复制数据）
    auto start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < 1000; ++i) {
        std::string substr = longString.substr(1000000, 3); // 复制 "xyz"
        // 处理子字符串
        if (substr != "xyz") break;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto durationString = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "std::string::substr 耗时: " << durationString.count() << " 微秒" << std::endl;
    
    // 测试 std::string_view（不复制数据）
    start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < 1000; ++i) {
        std::string_view substrView(longString.data() + 1000000, 3); // 不复制
        // 处理子视图
        if (substrView != "xyz") break;
    }
    
    end = std::chrono::high_resolution_clock::now();
    auto durationView = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "std::string_view 耗时: " << durationView.count() << " 微秒" << std::endl;
    
    std::cout << "性能提升倍数: " << static_cast<double>(durationString.count()) / durationView.count() << "x" << std::endl;
    
    std::cout << std::endl;
}

// 5. 注意事项和最佳实践
void caveatsAndBestPractices() {
    std::cout << "=== 5. std::string_view 注意事项和最佳实践 ===\n";
    
    std::cout << "注意事项：\n";
    
    // 1. 不要存储指向临时对象的视图
    std::string_view danglingView;
    {
        std::string temp = "临时字符串";
        danglingView = temp; // 危险！temp 销毁后视图将悬空
    }
    // std::cout << danglingView << std::endl; // 未定义行为！
    std::cout << "1. 不要存储指向临时对象的 std::string_view\n";
    
    // 2. 视图不拥有数据，原始数据的生命周期必须长于视图
    std::string str = "安全的字符串";
    std::string_view safeView = str;
    std::cout << "2. 确保原始数据的生命周期长于视图\n";
    
    // 3. 修改原始数据会影响视图
    str[0] = 'S';
    std::cout << "3. 修改原始数据会影响视图: " << safeView << std::endl;
    
    // 最佳实践
    std::cout << "\n最佳实践：\n";
    std::cout << "1. 在函数参数中优先使用 std::string_view 替代 const std::string&\n";
    std::cout << "2. 对于不需要修改的字符串，使用 std::string_view 提高性能\n";
    std::cout << "3. 当需要存储字符串时，使用 std::string 而不是 std::string_view\n";
    std::cout << "4. 使用 std::string_view::substr() 替代 std::string::substr() 进行临时字符串操作\n";
    
    std::cout << std::endl;
}

// 6. 与 const char* 的比较
void compareWithConstChar() {
    std::cout << "=== 6. std::string_view 与 const char* 的比较 ===\n";
    
    const char* cstr = "C 风格字符串";
    std::string_view sv = "string_view 字符串";
    
    std::cout << "const char*: " << cstr << std::endl;
    std::cout << "std::string_view: " << sv << std::endl;
    
    // string_view 提供了更多功能
    std::cout << "\nstd::string_view 额外功能: " << std::endl;
    std::cout << "- 内置长度信息: " << sv.length() << std::endl;
    std::cout << "- 子字符串操作: " << sv.substr(0, 11) << std::endl;
    // C++17 兼容的前缀检查
    std::cout << "- 前缀检查: " << (sv.size() >= 6 && sv.substr(0, 6) == "string") << std::endl;
    std::cout << "- 安全比较操作" << std::endl;
    
    std::cout << "\nconst char* 缺点: " << std::endl;
    std::cout << "- 需要手动计算长度 (strlen)" << std::endl;
    std::cout << "- 子字符串需要复制" << std::endl;
    std::cout << "- 容易出现空指针和缓冲区溢出问题" << std::endl;
    
    std::cout << std::endl;
}

// 在函数外部定义辅助函数
const std::vector<std::string>& getStrings() {
    static std::vector<std::string> strings = {"apple", "banana", "cherry"};
    return strings;
}

// C++17 兼容的字符串前缀检查
bool starts_with(const std::string& str, std::string_view prefix) {
    return str.size() >= prefix.size() && str.substr(0, prefix.size()) == prefix;
}

std::string_view findFirstFruit(std::string_view prefix) {
    const auto& fruits = getStrings();
    for (const auto& fruit : fruits) {
        if (starts_with(fruit, prefix)) {
            return fruit; // 返回视图，原始数据存储在静态向量中
        }
    }
    return {}; // 返回空视图
}

// 7. 在函数中的使用
void functionUsage() {
    std::cout << "=== 7. std::string_view 在函数中的使用 ===\n";
    
    // 函数参数使用 std::string_view
    auto printStringInfo = [](std::string_view sv) {
        std::cout << "字符串: " << sv << std::endl;
        std::cout << "长度: " << sv.length() << std::endl;
        // C++17 兼容的 starts_with 实现
        bool starts_with_H = !sv.empty() && sv[0] == 'H';
        std::cout << "是否以 'H' 开头: " << starts_with_H << std::endl;
        // C++17 兼容的 ends_with 实现
        bool ends_with_exclaim = !sv.empty() && sv.back() == '!';
        std::cout << "是否以 '!' 结尾: " << ends_with_exclaim << std::endl;
    };
    
    // 可以传递不同类型的字符串
    printStringInfo("Hello!"); // 字符串字面量
    
    std::string str = "World!";
    printStringInfo(str); // std::string
    
    const char* cstr = "C string";
    printStringInfo(cstr); // C 风格字符串
    
    std::string_view sv = "string_view";
    printStringInfo(sv); // std::string_view
    
    auto fruit = findFirstFruit("b");
    std::cout << "\n找到的水果: " << fruit << std::endl;
    
    std::cout << std::endl;
}

// 8. 实际应用示例
void practicalApplications() {
    std::cout << "=== 8. std::string_view 实际应用示例 ===\n";
    
    // 示例1: 解析 CSV 行
    auto parseCSVLine = [](std::string_view line) {
        std::vector<std::string_view> fields;
        size_t start = 0;
        
        while (start < line.length()) {
            size_t end = line.find(',', start);
            if (end == std::string_view::npos) {
                end = line.length();
            }
            fields.push_back(line.substr(start, end - start));
            start = end + 1;
        }
        
        return fields;
    };
    
    std::string csvLine = "John,Doe,30,Engineer,New York";
    auto fields = parseCSVLine(csvLine);
    
    std::cout << "解析 CSV 行: " << csvLine << std::endl;
    std::cout << "字段数: " << fields.size() << std::endl;
    for (size_t i = 0; i < fields.size(); ++i) {
        std::cout << "字段 " << i + 1 << ": " << fields[i] << std::endl;
    }
    
    // 示例2: 查找字符串
    std::vector<std::string> words = {"apple", "banana", "cherry", "date", "elderberry"};
    std::string_view searchTerm = "berry";
    
    std::cout << "\n在单词列表中查找包含 '" << searchTerm << "' 的单词: " << std::endl;
    for (const auto& word : words) {
        std::string_view wordView = word;
        if (wordView.find(searchTerm) != std::string_view::npos) {
            std::cout << "- " << word << std::endl;
        }
    }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "C++17 std::string_view 特性演示\n";
    std::cout << "==================================\n\n";
    
    basicUsage();
    interactionWithString();
    stringOperations();
    performanceDemo();
    caveatsAndBestPractices();
    compareWithConstChar();
    functionUsage();
    practicalApplications();
    
    std::cout << "演示结束！\n";
    return 0;
}