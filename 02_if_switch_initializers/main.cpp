#include <iostream>
#include <map>
#include <optional>
#include <memory>

// 3. 结合结构化绑定使用
struct Data {
    int code;
    std::string message;
};

Data getData() {
    return {200, "Success"};
}

// 4. 结合智能指针使用
std::optional<std::unique_ptr<int>> createInt(bool success) {
    if (success) {
        return std::make_unique<int>(42);
    }
    return std::nullopt;
}

int main() {
    // 1. if语句中的初始化器
    std::map<std::string, int> myMap = {
        {"apple", 10},
        {"banana", 20},
        {"orange", 30}
    };

    // 在if条件中初始化迭代器
    if (auto it = myMap.find("banana"); it != myMap.end()) {
        std::cout << "Found banana: " << it->second << std::endl;
    } else {
        std::cout << "Banana not found" << std::endl;
    }

    // 迭代器it的作用域仅限于if语句块

    // 2. switch语句中的初始化器
    int value = 2;

    switch (auto result = value * 2; result) {
        case 1:
            std::cout << "Result is 1" << std::endl;
            break;
        case 2:
            std::cout << "Result is 2" << std::endl;
            break;
        case 4:
            std::cout << "Result is 4" << std::endl;
            break;
        default:
            std::cout << "Result is " << result << std::endl;
            break;
    }

    if (auto [code, message] = getData(); code == 200) {
        std::cout << "Success: " << message << std::endl;
    } else {
        std::cout << "Error: " << message << std::endl;
    }

    if (auto opt = createInt(true); opt) {
        std::cout << "Created int: " << *opt.value() << std::endl;
    }

    return 0;
}