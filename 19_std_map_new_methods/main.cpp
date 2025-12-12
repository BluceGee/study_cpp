#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <chrono>
#include <utility>
#include <memory>

// 1. 基本的try_emplace使用示例
void basic_try_emplace_example() {
    std::cout << "\n1. 基本的try_emplace使用示例\n";
    std::cout << "------------------------------\n";
    
    std::map<std::string, int> scores;
    
    // 使用try_emplace插入新元素
    auto [it1, success1] = scores.try_emplace("Alice", 90);
    std::cout << "插入Alice: " << std::boolalpha << success1 << ", 分数: " << it1->second << std::endl;
    
    // 尝试插入已存在的键
    auto [it2, success2] = scores.try_emplace("Alice", 100);
    std::cout << "再次插入Alice: " << std::boolalpha << success2 << ", 分数: " << it2->second << std::endl;
    
    // 一次插入多个元素
    scores.try_emplace("Bob", 85);
    scores.try_emplace("Charlie", 92);
    
    // 打印所有元素
    std::cout << "\n所有分数: \n";
    for (const auto& [name, score] : scores) {
        std::cout << name << ": " << score << std::endl;
    }
}

// 2. 基本的insert_or_assign使用示例
void basic_insert_or_assign_example() {
    std::cout << "\n2. 基本的insert_or_assign使用示例\n";
    std::cout << "----------------------------------\n";
    
    std::map<std::string, std::string> capitals;
    
    // 使用insert_or_assign插入新元素
    auto [it1, success1] = capitals.insert_or_assign("France", "Paris");
    std::cout << "插入France: " << std::boolalpha << success1 << ", 首都: " << it1->second << std::endl;
    
    // 使用insert_or_assign更新已存在的元素
    auto [it2, success2] = capitals.insert_or_assign("France", "New Paris");
    std::cout << "更新France: " << std::boolalpha << success2 << ", 首都: " << it2->second << std::endl;
    
    // 一次插入多个元素
    capitals.insert_or_assign("Germany", "Berlin");
    capitals.insert_or_assign("Japan", "Tokyo");
    
    // 打印所有元素
    std::cout << "\n所有首都: \n";
    for (const auto& [country, capital] : capitals) {
        std::cout << country << ": " << capital << std::endl;
    }
}

// 3. 与传统insert方法的比较
void compare_with_traditional_insert() {
    std::cout << "\n3. 与传统insert方法的比较\n";
    std::cout << "------------------------\n";
    
    std::map<int, std::string> traditional_map;
    std::map<int, std::string> try_emplace_map;
    std::map<int, std::string> insert_or_assign_map;
    
    // 传统insert方法
    std::cout << "传统insert方法: \n";
    traditional_map.insert(std::make_pair(1, "One"));  // 使用make_pair
    traditional_map.insert({2, "Two"});  // 使用初始化列表
    
    // 尝试插入已存在的键
    auto result = traditional_map.insert({1, "New One"});
    std::cout << "插入已存在的键: " << std::boolalpha << result.second << ", 值: " << result.first->second << std::endl;
    
    // try_emplace方法
    std::cout << "\ntry_emplace方法: \n";
    try_emplace_map.try_emplace(1, "One");
    try_emplace_map.try_emplace(2, "Two");
    
    // insert_or_assign方法
    std::cout << "\ninsert_or_assign方法: \n";
    insert_or_assign_map.insert_or_assign(1, "One");
    insert_or_assign_map.insert_or_assign(2, "Two");
    auto [it, inserted] = insert_or_assign_map.insert_or_assign(1, "New One");
    std::cout << "更新已存在的键: " << std::boolalpha << inserted << ", 新值: " << it->second << std::endl;
}

// 4. 处理不可复制但可移动的对象
class NonCopyable {  // 不可复制但可移动的类
public:
    NonCopyable(int value) : value_(value) {
        std::cout << "构造NonCopyable: " << value_ << std::endl;
    }
    
    // 禁用复制构造函数
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;
    
    // 启用移动构造函数
    NonCopyable(NonCopyable&& other) noexcept : value_(other.value_) {
        std::cout << "移动NonCopyable: " << value_ << std::endl;
        other.value_ = -1;
    }
    
    NonCopyable& operator=(NonCopyable&& other) noexcept {
        if (this != &other) {
            value_ = other.value_;
            other.value_ = -1;
        }
        return *this;
    }
    
    int get_value() const { return value_; }
    
private:
    int value_;
};

void non_copyable_objects_example() {
    std::cout << "\n4. 处理不可复制但可移动的对象\n";
    std::cout << "----------------------------------\n";
    
    std::map<int, NonCopyable> non_copyable_map;
    
    // 传统insert方法需要创建临时对象然后移动
    std::cout << "\n使用传统insert方法: \n";
    NonCopyable obj1(100);
    non_copyable_map.insert(std::make_pair(1, std::move(obj1)));
    
    // try_emplace方法可以直接在容器中构造对象
    std::cout << "\n使用try_emplace方法: \n";
    non_copyable_map.try_emplace(2, 200);  // 直接在容器中构造
    
    // insert_or_assign方法也可以直接构造
    std::cout << "\n使用insert_or_assign方法: \n";
    non_copyable_map.insert_or_assign(3, 300);
    
    // 打印所有元素
    std::cout << "\n所有元素: \n";
    for (const auto& [key, value] : non_copyable_map) {
        std::cout << key << ": " << value.get_value() << std::endl;
    }
}

// 5. 与智能指针一起使用
void smart_pointers_example() {
    std::cout << "\n5. 与智能指针一起使用\n";
    std::cout << "------------------------\n";
    
    std::map<int, std::unique_ptr<std::string>> ptr_map;
    
    // 使用try_emplace插入unique_ptr
    std::cout << "使用try_emplace插入unique_ptr: \n";
    auto [it1, success1] = ptr_map.try_emplace(1, std::make_unique<std::string>("Hello"));
    std::cout << "插入成功: " << std::boolalpha << success1 << ", 值: " << *it1->second << std::endl;
    
    // 使用insert_or_assign更新unique_ptr
    std::cout << "使用insert_or_assign更新unique_ptr: \n";
    auto [it2, success2] = ptr_map.insert_or_assign(1, std::make_unique<std::string>("World"));
    std::cout << "插入/更新: " << std::boolalpha << success2 << ", 新值: " << *it2->second << std::endl;
}

// 6. 性能比较：新方法 vs 传统方法
void performance_comparison() {
    std::cout << "\n6. 性能比较：新方法 vs 传统方法\n";
    std::cout << "--------------------------------\n";
    
    const int elements = 100000;
    
    // 测试try_emplace与传统insert
    std::map<int, int> map1, map2;
    
    // try_emplace性能
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < elements; ++i) {
        map1.try_emplace(i, i * 2);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto try_emplace_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    // 传统insert性能
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < elements; ++i) {
        map2.insert({i, i * 2});
    }
    end = std::chrono::high_resolution_clock::now();
    auto insert_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "插入" << elements << "个元素: \n";
    std::cout << "try_emplace耗时: " << try_emplace_time << " ms\n";
    std::cout << "传统insert耗时: " << insert_time << " ms\n";
    std::cout << "try_emplace比传统insert快: " << (100.0 * (insert_time - try_emplace_time) / insert_time) << "%\n";
}

// 7. 实际应用示例：用户会话管理
void session_management_example() {
    std::cout << "\n7. 实际应用示例：用户会话管理\n";
    std::cout << "------------------------------\n";
    
    struct Session {
        std::string username;
        int login_time;
        std::vector<std::string> permissions;
        
        Session(std::string user, int time, std::vector<std::string> perms)
            : username(std::move(user)), login_time(time), permissions(std::move(perms)) {}
    };
    
    std::map<std::string, Session> user_sessions;
    
    // 登录新用户
    auto login = [&](const std::string& user, int time, std::vector<std::string> perms) {
        auto [it, success] = user_sessions.try_emplace(user, user, time, std::move(perms));
        if (success) {
            std::cout << user << " 登录成功\n";
        } else {
            std::cout << user << " 已登录\n";
        }
    };
    
    // 更新用户会话
    auto update_session = [&](const std::string& user, int new_time) {
        auto it = user_sessions.find(user);
        if (it != user_sessions.end()) {
            it->second.login_time = new_time;
            std::cout << user << " 会话已更新\n";
        } else {
            std::cout << user << " 未登录\n";
        }
    };
    
    // 使用insert_or_assign更新或登录
    auto login_or_update = [&](const std::string& user, int time, std::vector<std::string> perms) {
        user_sessions.insert_or_assign(user, Session(user, time, std::move(perms)));
        std::cout << user << " 已登录或会话更新\n";
    };
    
    // 测试
    login("Alice", 1000, {"read", "write"});
    login("Bob", 1005, {"read"});
    login("Alice", 1010, {"admin"});  // 不会替换
    update_session("Alice", 1015);
    login_or_update("Charlie", 1020, {"read", "write", "delete"});
    login_or_update("Bob", 1025, {"read", "write"});  // 会替换
    
    // 打印所有会话
    std::cout << "\n所有用户会话: \n";
    for (const auto& [user, session] : user_sessions) {
        std::cout << "用户: " << session.username << ", 登录时间: " << session.login_time << ", 权限: ";
        for (const auto& perm : session.permissions) {
            std::cout << perm << " ";
        }
        std::cout << std::endl;
    }
}

// 8. 与结构化绑定结合使用
void with_structured_bindings() {
    std::cout << "\n8. 与结构化绑定结合使用\n";
    std::cout << "------------------------\n";
    
    std::map<std::string, double> product_prices;
    
    // 使用结构化绑定和try_emplace
    auto [it1, inserted1] = product_prices.try_emplace("Apple", 1.99);
    if (inserted1) {
        auto& [name1, price1] = *it1;
        std::cout << "插入新品: " << name1 << " - $" << price1 << std::endl;
    }
    
    // 使用结构化绑定和insert_or_assign
    auto [it2, inserted2] = product_prices.insert_or_assign("Banana", 0.99);
    auto& [name2, price2] = *it2;
    std::cout << (inserted2 ? "插入" : "更新") << "商品: " << name2 << " - $" << price2 << std::endl;
    
    // 更新已存在的商品
    auto [it3, inserted3] = product_prices.insert_or_assign("Apple", 2.49);
    auto& [name3, price3] = *it3;
    std::cout << (inserted3 ? "插入" : "更新") << "商品: " << name3 << " - $" << price3 << std::endl;
}

// 9. 批量插入与效率
void batch_insert_example() {
    std::cout << "\n9. 批量插入与效率\n";
    std::cout << "------------------\n";
    
    std::map<int, std::string> batch_map;
    
    // 批量插入数据
    std::vector<std::pair<int, std::string>> batch_data = {
        {1, "One"}, {2, "Two"}, {3, "Three"}, {4, "Four"}, {5, "Five"}
    };
    
    // 使用try_emplace批量插入
    for (const auto& [key, value] : batch_data) {
        batch_map.try_emplace(key, value);
    }
    
    // 使用insert_or_assign批量插入或更新
    std::vector<std::pair<int, std::string>> update_data = {
        {3, "Updated Three"}, {6, "Six"}, {7, "Seven"}
    };
    
    for (const auto& [key, value] : update_data) {
        batch_map.insert_or_assign(key, value);
    }
    
    // 打印结果
    std::cout << "批量操作后的map: \n";
    for (const auto& [key, value] : batch_map) {
        std::cout << key << ": " << value << std::endl;
    }
}

// 10. 复杂键类型示例
void complex_key_example() {
    std::cout << "\n10. 复杂键类型示例\n";
    std::cout << "------------------\n";
    
    // 使用pair作为键
    using Coordinate = std::pair<int, int>;
    std::map<Coordinate, std::string> coordinates;
    
    // 使用try_emplace插入
    coordinates.try_emplace(Coordinate{10, 20}, "Point A");
    coordinates.try_emplace(Coordinate{30, 40}, "Point B");
    
    // 尝试插入已存在的坐标
    auto [it, success] = coordinates.try_emplace(Coordinate{10, 20}, "New Point A");
    std::cout << "插入已存在坐标: " << std::boolalpha << success << ", 值: " << it->second << std::endl;
    
    // 使用insert_or_assign更新
    coordinates.insert_or_assign(Coordinate{30, 40}, "Updated Point B");
    
    // 打印所有坐标
    std::cout << "\n所有坐标点: \n";
    for (const auto& [coord, name] : coordinates) {
        std::cout << "(" << coord.first << ", " << coord.second << "): " << name << std::endl;
    }
}

int main() {
    std::cout << "C++17 std::map 新方法 (try_emplace/insert_or_assign) 示例\n";
    std::cout << "=====================================================\n";
    
    // 调用所有示例函数
    basic_try_emplace_example();
    basic_insert_or_assign_example();
    compare_with_traditional_insert();
    non_copyable_objects_example();
    smart_pointers_example();
    performance_comparison();
    session_management_example();
    with_structured_bindings();
    batch_insert_example();
    complex_key_example();
    
    std::cout << "\n=====================================================\n";
    std::cout << "所有示例演示完成！\n";
    
    return 0;
}