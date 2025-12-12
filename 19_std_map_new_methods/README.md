# C++17 特性：std::map 新方法 (try_emplace/insert_or_assign)

## 1. 特性简介

C++17为`std::map`和`std::unordered_map`容器引入了两个新的成员函数：
- `try_emplace(key, args...)`: 仅当键不存在时，才在映射中构造并插入一个新元素
- `insert_or_assign(key, value)`: 如果键不存在，则插入一个新元素；如果键已存在，则更新其值

这两个方法提供了更高效、更直观的方式来处理映射中的元素插入和更新操作。

## 2. 语法形式

### try_emplace
```cpp
template <class... Args>
pair<iterator, bool> try_emplace(const key_type& k, Args&&... args);

template <class... Args>
pair<iterator, bool> try_emplace(key_type&& k, Args&&... args);
```

### insert_or_assign
```cpp
template <class M>
pair<iterator, bool> insert_or_assign(const key_type& k, M&& obj);

template <class M>
pair<iterator, bool> insert_or_assign(key_type&& k, M&& obj);
```

## 3. 解决的问题

在C++17之前，处理映射元素的插入和更新存在以下问题：
- 使用`insert`方法时，如果键已存在，元素不会被更新，且可能会创建临时对象
- 使用`operator[]`方法时，即使键不存在，也会默认构造一个值，然后再赋值，这在某些情况下效率低下或不可行
- 对于不可复制但可移动的对象，处理方式不够灵活

## 4. 优点

1. **更高的效率**：避免不必要的对象构造和拷贝
2. **更直观的语义**：明确区分"仅插入"和"插入或更新"操作
3. **更好的异常安全性**：如果插入失败，不会有副作用
4. **更灵活的参数处理**：支持完美转发和原位构造
5. **对不可复制对象友好**：可以直接处理可移动但不可复制的类型

## 5. 适用场景

1. **需要条件插入**：仅当键不存在时才插入元素
2. **需要原子更新**：要么插入新元素，要么更新现有元素
3. **处理昂贵的对象**：避免不必要的对象构造和拷贝
4. **处理不可复制对象**：如使用智能指针或自定义不可复制类型
5. **性能敏感的应用**：减少内存分配和对象拷贝开销

## 6. 示例代码说明

### 示例1：基本的try_emplace使用

```cpp
std::map<std::string, int> scores;

// 仅当键不存在时插入
auto [it1, success1] = scores.try_emplace("Alice", 90);
auto [it2, success2] = scores.try_emplace("Alice", 100);  // 不会替换

std::cout << "Alice: " << scores["Alice"] << std::endl;  // 输出 90
```

### 示例2：基本的insert_or_assign使用

```cpp
std::map<std::string, int> scores;

// 插入新元素
auto [it1, success1] = scores.insert_or_assign("Alice", 90);
// 更新现有元素
auto [it2, success2] = scores.insert_or_assign("Alice", 100);

std::cout << "Alice: " << scores["Alice"] << std::endl;  // 输出 100
```

### 示例3：与传统insert方法的比较

```cpp
std::map<std::string, std::string> capitals;

// 传统方法：如果键已存在，不会更新
auto result1 = capitals.insert({"France", "Paris"});
auto result2 = capitals.insert({"France", "New Paris"});  // 不会替换

// 新方法：如果键已存在，会更新
capitals.insert_or_assign("France", "New Paris");
```

### 示例4：处理不可复制但可移动的对象

```cpp
class NonCopyable {
public:
    NonCopyable(int value) : value_(value) {}
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;
    NonCopyable(NonCopyable&& other) noexcept : value_(other.value_) {}
    NonCopyable& operator=(NonCopyable&& other) noexcept { /* 实现省略 */ }
private:
    int value_;
};

std::map<std::string, NonCopyable> data;
// 可以使用try_emplace直接构造不可复制对象
data.try_emplace("key", 42);
// 可以使用insert_or_assign更新不可复制对象
data.insert_or_assign("key", NonCopyable(100));
```

### 示例5：与智能指针一起使用

```cpp
std::map<std::string, std::unique_ptr<int>> ptr_map;

// 直接在map中构造unique_ptr
ptr_map.try_emplace("key1", std::make_unique<int>(42));

// 更新unique_ptr
ptr_map.insert_or_assign("key1", std::make_unique<int>(100));
```

### 示例6：性能比较

```cpp
std::map<std::string, std::string> map1, map2;

// 传统方法
auto start1 = std::chrono::high_resolution_clock::now();
for (int i = 0; i < 100000; ++i) {
    auto key = "key" + std::to_string(i % 1000);
    auto it = map1.find(key);
    if (it != map1.end()) {
        it->second = "value" + std::to_string(i);
    } else {
        map1.insert({key, "value" + std::to_string(i)});
    }
}
auto end1 = std::chrono::high_resolution_clock::now();

// 新方法
auto start2 = std::chrono::high_resolution_clock::now();
for (int i = 0; i < 100000; ++i) {
    auto key = "key" + std::to_string(i % 1000);
    map2.insert_or_assign(key, "value" + std::to_string(i));
}
auto end2 = std::chrono::high_resolution_clock::now();

// 比较时间
```

### 示例7：实际应用示例：用户会话管理

```cpp
struct Session {
    std::string username;
    int login_time;
    std::vector<std::string> permissions;
};

std::map<std::string, Session> user_sessions;

// 登录新用户
auto [it, success] = user_sessions.try_emplace("Alice", "Alice", 1000, {"read", "write"});

// 更新用户会话
user_sessions.insert_or_assign("Alice", Session("Alice", 1010, {"read", "write", "admin"}));
```

### 示例8：与结构化绑定结合使用

```cpp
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
```

### 示例9：批量插入与效率

```cpp
std::map<int, std::string> batch_map;

// 批量插入数据
std::vector<std::pair<int, std::string>> batch_data = {
    {1, "One"}, {2, "Two"}, {3, "Three"}
};

// 使用try_emplace批量插入
for (const auto& [key, value] : batch_data) {
    batch_map.try_emplace(key, value);
}

// 使用insert_or_assign批量插入或更新
std::vector<std::pair<int, std::string>> update_data = {
    {3, "Updated Three"}, {4, "Six"}
};

for (const auto& [key, value] : update_data) {
    batch_map.insert_or_assign(key, value);
}
```

### 示例10：复杂键类型示例

```cpp
// 使用pair作为键
using Coordinate = std::pair<int, int>;
std::map<Coordinate, std::string> coordinates;

// 使用try_emplace插入
coordinates.try_emplace(Coordinate{10, 20}, "Point A");
coordinates.try_emplace(Coordinate{30, 40}, "Point B");

// 使用insert_or_assign更新
coordinates.insert_or_assign(Coordinate{30, 40}, "Updated Point B");
```

## 7. 编译运行方法

```bash
g++ -std=c++17 main.cpp -o map_new_methods
sudo ./map_new_methods
```

## 8. 输出示例

```
C++17 std::map 新方法 (try_emplace/insert_or_assign) 示例
=====================================================

1. 基本的try_emplace使用
------------------------
插入Alice: 成功
插入Alice: 失败 (键已存在)
当前分数: Alice: 90

2. 基本的insert_or_assign使用
-----------------------------
插入Bob: 成功
更新Bob: 成功
当前分数: Bob: 100

3. 与传统insert方法的比较
------------------------
传统insert插入France: 成功
传统insert更新France: 失败
新insert_or_assign更新France: 成功
当前首都: France: New Paris

4. 处理不可复制但可移动的对象
-----------------------------
使用try_emplace插入: 成功
使用insert_or_assign更新: 成功
对象值: 100

5. 与智能指针一起使用
----------------------
插入key1: 成功
更新key1: 成功
指针值: 100

6. 性能比较
------------
传统方法耗时: 58349微秒
新方法耗时: 47632微秒
新方法比传统方法快约18.4%

7. 实际应用示例：用户会话管理
------------------------------
Alice 登录成功
Bob 登录成功
Alice 已登录
Alice 会话已更新
Charlie 已登录或会话更新
Bob 已登录或会话更新

所有用户会话: 
用户: Alice, 登录时间: 1015, 权限: read write 
用户: Bob, 登录时间: 1025, 权限: read write 
用户: Charlie, 登录时间: 1020, 权限: read write delete 

8. 与结构化绑定结合使用
------------------------
插入新品: Apple - $1.99
插入商品: Banana - $0.99
更新商品: Apple - $2.49

9. 批量插入与效率
------------------
批量操作后的map: 
1: One
2: Two
3: Updated Three
4: Six
5: Five
6: Six
7: Seven

10. 复杂键类型示例
------------------
插入已存在坐标: false, 值: Point A

所有坐标点: 
(10, 20): Point A
(30, 40): Updated Point B

=====================================================
所有示例演示完成！
```

## 9. 与传统方法的比较

| 操作类型 | 传统方法 | 新方法 | 优势 |
|---------|---------|-------|------|
| 仅插入（键不存在时） | `insert` | `try_emplace` | 原位构造，避免临时对象 |
| 插入或更新 | `find` + `insert`/`operator=` | `insert_or_assign` | 原子操作，代码更简洁 |
| 处理不可复制对象 | 复杂 | `try_emplace`/`insert_or_assign` | 直接支持移动语义 |
| 性能 | 一般 | 更好 | 减少不必要的构造和拷贝 |

## 10. 注意事项和最佳实践

1. **选择合适的方法**：
   - 仅需插入时使用`try_emplace`
   - 需要插入或更新时使用`insert_or_assign`

2. **参数传递**：
   - 对于键，尽量使用右值引用避免拷贝
   - 对于值，使用完美转发提高效率

3. **返回值利用**：
   - 利用返回的迭代器和布尔值判断操作结果
   - 结合结构化绑定使代码更简洁

4. **异常处理**：
   - 如果元素构造抛出异常，`try_emplace`不会改变容器
   - `insert_or_assign`在插入时的异常处理与`insert`类似

5. **与其他C++17特性结合**：
   - 与结构化绑定结合使用，提高代码可读性
   - 与智能指针结合使用，管理动态资源

## 11. 总结

C++17引入的`try_emplace`和`insert_or_assign`方法为`std::map`和`std::unordered_map`提供了更高效、更直观的元素插入和更新方式。它们解决了传统方法存在的效率问题和灵活性限制，特别是在处理昂贵对象或不可复制对象时表现出色。

这些新方法不仅提高了代码的性能，还增强了代码的可读性和可维护性，是C++17中值得广泛使用的特性之一。