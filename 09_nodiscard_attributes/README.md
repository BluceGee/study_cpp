# C++17 [[nodiscard]] 属性特性

## 特性简介

[[nodiscard]] 是 C++17 引入的一个属性（attribute），用于标记函数或类，提示编译器在调用者忽略其返回值时产生警告。

### 语法形式

**标记函数**：
```cpp
[[nodiscard]] return_type function_name(parameters) {
    // 函数体
}
```

**标记类**：
```cpp
[[nodiscard]] class ClassName {
    // 类定义
};
```

**C++20 扩展（带消息）**：
```cpp
[[nodiscard("请检查返回值")]] return_type function_name(parameters) {
    // 函数体
}
```

## 解决的问题

在 C++17 之前，当函数返回值包含重要信息（如错误码、资源句柄等）但被调用者忽略时，编译器不会发出警告，这可能导致：
1. **资源泄漏**：忽略返回的资源句柄导致资源无法释放
2. **错误未处理**：忽略错误码导致错误未被及时发现和处理
3. **逻辑错误**：忽略函数返回的关键结果导致程序逻辑错误
4. **难以调试**：问题在程序运行后期才暴露，难以定位根因

## 特性优点

1. **提高代码质量**：强制调用者关注函数返回值
2. **减少资源泄漏**：确保资源得到正确释放
3. **提前发现错误**：在编译时发现潜在的逻辑错误
4. **增强可读性**：明确指出函数返回值的重要性
5. **兼容性好**：与现有代码完全兼容
6. **灵活性高**：可以应用于函数和类
7. **C++20 扩展**：支持自定义警告消息（C++20）

## 适用场景

1. **返回错误码的函数**：确保错误码被检查
2. **资源管理函数**：防止资源泄漏
3. **工厂函数**：确保创建的对象被使用
4. **可能失败的操作**：如文件操作、网络连接等
5. **返回智能指针的函数**：确保智能指针被正确管理
6. **状态查询函数**：确保查询结果被使用
7. **性能关键函数**：确保昂贵的计算结果被利用

## 示例代码说明

本示例展示了 [[nodiscard]] 的多种用法：

1. **基本的[[nodiscard]]函数**：标记一个简单的计算函数，提示调用者不要忽略计算结果
2. **[[nodiscard]]与错误码**：返回枚举类型的错误码，确保调用者检查操作结果
3. **[[nodiscard]]与文件操作**：标记文件写入函数，提示调用者检查操作是否成功
4. **[[nodiscard]]与资源管理**：标记Resource类，确保资源对象被正确处理
5. **[[nodiscard]]工厂函数**：标记创建资源的工厂函数，防止资源泄漏
6. **智能指针工厂**：标记返回unique_ptr的工厂函数，确保智能指针被正确管理
7. **数据库连接**：标记数据库连接函数，确保连接状态被检查

## 编译和运行

```bash
mkdir -p build
cd build
cmake ..
make -j4
./nodiscard_attributes
```

## 输出示例

```
1. 基本的[[nodiscard]]函数：
计算结果: 8

2. [[nodiscard]]与错误码：
操作失败，错误码: 1

3. [[nodiscard]]与文件操作：
写入文件 test.txt 成功

4. [[nodiscard]]与资源管理：
资源 Resource1 已获取
资源 Resource1 已释放
资源 Resource2 已获取
资源 Resource2 已正确释放

5. [[nodiscard]]与数据库连接：
连接到数据库 test_db 成功
断开数据库连接

6. 演示资源泄漏场景：
资源 MovedResource 已获取
资源 MovedResource 已释放

7. [[nodiscard]]在实际开发中的最佳实践：
- 对返回错误码的函数使用[[nodiscard]]
- 对返回资源的工厂函数使用[[nodiscard]]
- 对返回智能指针的函数使用[[nodiscard]]
- 对可能失败的操作使用[[nodiscard]]
- 不要对void返回类型的函数使用[[nodiscard]]
- 不要对总是成功的操作使用[[nodiscard]]
```

## 最佳实践

### 应该使用 [[nodiscard]] 的情况

1. **返回错误码的函数**：
   ```cpp
   [[nodiscard]] ErrorCode perform_operation(int value) {
       // ...
   }
   ```

2. **资源管理函数**：
   ```cpp
   [[nodiscard]] std::unique_ptr<Resource> create_resource() {
       // ...
   }
   ```

3. **工厂函数**：
   ```cpp
   [[nodiscard]] Resource create_resource(const std::string& name) {
       // ...
   }
   ```

4. **可能失败的操作**：
   ```cpp
   [[nodiscard]] bool open_file(const std::string& filename) {
       // ...
   }
   ```

### 不应该使用 [[nodiscard]] 的情况

1. **返回 void 的函数**：
   ```cpp
   // 错误用法
   [[nodiscard]] void print_message(const std::string& message) {
       // ...
   }
   ```

2. **总是成功的操作**：
   ```cpp
   // 不必要的用法
   [[nodiscard]] bool always_success() {
       return true;
   }
   ```

3. **返回值不重要的函数**：
   ```cpp
   // 不必要的用法
   [[nodiscard]] int get_internal_state() {
       return internal_state;
   }
   ```

## 注意事项

1. **编译器支持**：确保使用支持 C++17 的编译器（如 GCC 7+、Clang 5+、MSVC 2017+）
2. **C++20 扩展**：带消息的 [[nodiscard]] 是 C++20 特性，在 C++17 中不支持
3. **类标记**：标记类时，所有返回该类类型的函数调用都会被检查
4. **隐式转换**：标记的返回值如果发生隐式转换，仍然会触发警告
5. **显式忽略**：如果确实需要忽略返回值，可以使用 `(void)` 显式忽略：
   ```cpp
   (void)calculate_result(5, 3); // 显式忽略返回值，不会触发警告
   ```
6. **智能指针**：返回智能指针的函数尤其适合使用 [[nodiscard]]
7. **资源管理类**：管理资源的类适合使用 [[nodiscard]] 标记

## 与其他特性的结合

1. **智能指针**：与 `std::unique_ptr`、`std::shared_ptr` 结合使用，防止智能指针泄漏
2. **异常处理**：与异常处理结合，确保错误被正确处理
3. **RAII**：与 RAII 资源管理机制结合，确保资源正确释放
4. **错误码**：与枚举类型的错误码结合，确保错误被检查
5. **C++20 特性**：在 C++20 中与带消息的 [[nodiscard]] 结合，提供更详细的警告信息

[[nodiscard]] 是 C++17 中一个简单但非常有用的特性，它可以帮助开发者编写更安全、更可靠的代码，减少资源泄漏和错误未处理的情况。通过合理使用 [[nodiscard]]，可以提高代码质量，减少调试时间，使程序更加健壮。