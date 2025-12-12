#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

// 1. 基本的[[nodiscard]]函数
[[nodiscard]] int calculate_result(int a, int b) {
    return a + b;
}

// 2. [[nodiscard]]函数返回错误码
enum class ErrorCode {
    Success,
    InvalidInput,
    OutOfMemory,
    FileNotFound
};

[[nodiscard]] ErrorCode perform_operation(int value) {
    if (value < 0) {
        return ErrorCode::InvalidInput;
    }
    if (value > 1000000) {
        return ErrorCode::OutOfMemory;
    }
    return ErrorCode::Success;
}

// 3. C++20扩展：带消息的[[nodiscard]]
// 注意：这是C++20特性，在C++17中不支持消息参数
// [[nodiscard("请检查文件操作结果")]]
[[nodiscard]] bool write_to_file(const std::string& filename, const std::string& content) {
    // 模拟文件写入操作
    if (filename.empty()) {
        return false;
    }
    std::cout << "写入文件 " << filename << " 成功" << std::endl;
    return true;
}

// 4. [[nodiscard]]在类上的应用
[[nodiscard]] class Resource {
private:
    std::string name;
    bool acquired = false;
public:
    Resource(const std::string& resource_name) : name(resource_name) {
        acquired = true;
        std::cout << "资源 " << name << " 已获取" << std::endl;
    }
    
    ~Resource() {
        if (acquired) {
            std::cout << "资源 " << name << " 未释放，可能导致内存泄漏！" << std::endl;
        } else {
            std::cout << "资源 " << name << " 已正确释放" << std::endl;
        }
    }
    
    // 禁止拷贝
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    
    // 允许移动
    Resource(Resource&& other) noexcept : name(std::move(other.name)), acquired(other.acquired) {
        other.acquired = false;
    }
    
    Resource& operator=(Resource&& other) noexcept {
        if (this != &other) {
            name = std::move(other.name);
            acquired = other.acquired;
            other.acquired = false;
        }
        return *this;
    }
    
    // 释放资源的方法
    void release() {
        if (acquired) {
            acquired = false;
            std::cout << "资源 " << name << " 已释放" << std::endl;
        }
    }
    
    bool is_acquired() const {
        return acquired;
    }
};

// 5. [[nodiscard]]工厂函数
[[nodiscard]] Resource create_resource(const std::string& name) {
    return Resource(name);
}

// 6. 使用[[nodiscard]]的智能指针工厂
[[nodiscard]] std::unique_ptr<Resource> create_unique_resource(const std::string& name) {
    return std::make_unique<Resource>(name);
}

// 7. [[nodiscard]]与异常安全
class DatabaseConnection {
private:
    bool connected = false;
public:
    DatabaseConnection() = default;
    
    [[nodiscard]] bool connect(const std::string& db_name) {
        // 模拟数据库连接
        if (db_name.empty()) {
            return false;
        }
        connected = true;
        std::cout << "连接到数据库 " << db_name << " 成功" << std::endl;
        return true;
    }
    
    bool disconnect() {
        if (connected) {
            connected = false;
            std::cout << "断开数据库连接" << std::endl;
            return true;
        }
        return false;
    }
    
    bool is_connected() const {
        return connected;
    }
    
    ~DatabaseConnection() {
        if (connected) {
            std::cout << "数据库连接未关闭，可能导致连接泄漏！" << std::endl;
        }
    }
};

// 8. 不适用于[[nodiscard]]的情况
void print_message(const std::string& message) {
    std::cout << message << std::endl;
    // 这个函数不返回值，不需要[[nodiscard]]
}

int main() {
    std::cout << "1. 基本的[[nodiscard]]函数：" << std::endl;
    // 下面这行代码会产生警告，因为忽略了[[nodiscard]]函数的返回值
    // calculate_result(5, 3);
    
    // 正确用法：使用返回值
    int result = calculate_result(5, 3);
    std::cout << "计算结果: " << result << std::endl;

    std::cout << "\n2. [[nodiscard]]与错误码：" << std::endl;
    // 下面这行代码会产生警告
    // perform_operation(-1);
    
    // 正确用法：检查错误码
    ErrorCode ec = perform_operation(-1);
    if (ec != ErrorCode::Success) {
        std::cout << "操作失败，错误码: " << static_cast<int>(ec) << std::endl;
    }

    std::cout << "\n3. [[nodiscard]]与文件操作：" << std::endl;
    // 下面这行代码会产生警告
    // write_to_file("", "内容");
    
    // 正确用法：检查操作结果
    bool success = write_to_file("test.txt", "Hello, World!");
    if (!success) {
        std::cout << "文件写入失败" << std::endl;
    }

    std::cout << "\n4. [[nodiscard]]与资源管理：" << std::endl;
    // 下面这行代码会产生警告，因为Resource类是[[nodiscard]]的
    // create_resource("TestResource");
    
    // 正确用法1：使用资源后释放
    Resource res1 = create_resource("Resource1");
    // 使用资源...
    res1.release();
    
    // 正确用法2：使用智能指针管理
    std::unique_ptr<Resource> res2 = create_unique_resource("Resource2");
    // 智能指针会自动释放资源

    std::cout << "\n5. [[nodiscard]]与数据库连接：" << std::endl;
    DatabaseConnection db;
    // 下面这行代码会产生警告
    // db.connect("test_db");
    
    // 正确用法：检查连接结果
    if (db.connect("test_db")) {
        // 执行数据库操作...
        db.disconnect();
    } else {
        std::cout << "数据库连接失败" << std::endl;
    }

    std::cout << "\n6. 演示资源泄漏场景：" << std::endl;
    // 注意：下面这行会产生警告并导致资源泄漏
    // create_resource("LeakedResource");
    
    // 正确用法：使用移动语义
    Resource res3 = std::move(create_resource("MovedResource"));
    res3.release();

    std::cout << "\n7. [[nodiscard]]在实际开发中的最佳实践：" << std::endl;
    std::cout << "- 对返回错误码的函数使用[[nodiscard]]" << std::endl;
    std::cout << "- 对返回资源的工厂函数使用[[nodiscard]]" << std::endl;
    std::cout << "- 对返回智能指针的函数使用[[nodiscard]]" << std::endl;
    std::cout << "- 对可能失败的操作使用[[nodiscard]]" << std::endl;
    std::cout << "- 不要对void返回类型的函数使用[[nodiscard]]" << std::endl;
    std::cout << "- 不要对总是成功的操作使用[[nodiscard]]" << std::endl;

    return 0;
}