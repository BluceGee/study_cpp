# C++17 特性：std::filesystem

## 特性简介

`std::filesystem` 是 C++17 标准引入的文件系统库，提供了一套统一、跨平台的文件和目录操作接口。它解决了 C++ 长期以来缺乏标准文件系统操作支持的问题，使开发者能够以一致的方式处理不同操作系统上的文件系统。

## 语法形式

使用 `std::filesystem` 需要包含头文件：

```cpp
#include <filesystem>

// 通常会创建命名空间别名以简化代码
namespace fs = std::filesystem;
```

## 解决的问题

在 C++17 之前，文件系统操作主要依赖于：
- 平台特定的 API（如 Windows API 或 POSIX API）
- 第三方库（如 Boost.Filesystem）
- C 标准库中的有限功能（如 `fopen`, `remove` 等）

这些方法存在以下问题：
- 代码不具有跨平台性
- API 设计不一致
- 功能不完整
- 错误处理方式不一致

`std::filesystem` 提供了统一的跨平台解决方案，解决了上述所有问题。

## 优点

1. **跨平台一致性**：在不同操作系统上提供相同的接口
2. **完整的功能集**：涵盖路径操作、文件操作、目录操作等所有常见需求
3. **类型安全**：使用强类型的 `fs::path` 类而不是原始字符串
4. **异常安全**：提供异常和错误码两种错误处理方式
5. **现代 C++ 设计**：支持迭代器、范围 for 循环等现代 C++ 特性
6. **可扩展性**：设计良好的接口便于未来扩展

## 适用场景

1. **文件管理应用**：需要创建、删除、复制、移动文件的应用
2. **目录操作**：需要创建、删除、遍历目录的应用
3. **文件系统分析**：需要统计文件数量、大小等信息的应用
4. **跨平台开发**：需要在不同操作系统上运行的应用
5. **文件格式转换工具**：需要处理文件路径和扩展名的工具
6. **配置文件管理**：需要读取和写入配置文件的应用

## 示例代码说明

### 1. 基本路径操作

```cpp
// 创建路径对象
fs::path currentPath = fs::current_path();

// 构建路径
fs::path filePath = currentPath / "test.txt";

// 路径组件
std::cout << "根路径: " << filePath.root_path() << std::endl;
std::cout << "相对路径: " << filePath.relative_path() << std::endl;
std::cout << "文件名: " << filePath.filename() << std::endl;
std::cout << "扩展名: " << filePath.extension() << std::endl;
std::cout << "去掉扩展名的文件名: " << filePath.stem() << std::endl;

// 路径修改
fs::path modifiedPath = filePath;
modifiedPath.replace_extension(".cpp");

// 路径转换
std::string strPath = filePath.string();
const char* cstrPath = filePath.c_str();
```

### 2. 文件操作

```cpp
// 创建文件
std::ofstream(testFile.string());

// 检查文件类型
std::cout << "是否为普通文件: " << (fs::is_regular_file(testFile) ? "是" : "否") << std::endl;

// 复制文件
fs::copy_file(testFile, anotherFile, fs::copy_options::overwrite_existing);

// 重命名文件
fs::rename(anotherFile, renamedFile);

// 删除文件
fs::remove(testFile);
```

### 3. 目录操作

```cpp
// 创建目录
bool created = fs::create_directory(testDir);

// 创建多级目录
created = fs::create_directories(subDir);

// 检查目录类型
std::cout << "是否为目录: " << (fs::is_directory(testDir) ? "是" : "否") << std::endl;

// 递归删除目录
fs::remove_all(testDir);
```

### 4. 文件状态和属性

```cpp
// 获取文件状态
fs::file_status status = fs::status(testFile);

// 文件类型
if (fs::is_regular_file(status)) {
    std::cout << "普通文件" << std::endl;
}

// 文件大小
uintmax_t size = fs::file_size(testFile);

// 最后修改时间
auto ftime = fs::last_write_time(testFile);
```

### 5. 目录遍历

```cpp
// 非递归遍历（仅当前目录）
for (const auto& entry : fs::directory_iterator(testDir)) {
    std::cout << (fs::is_directory(entry.status()) ? "[目录] " : "[文件] ") 
              << entry.path().filename() << std::endl;
}

// 递归遍历（包含子目录）
for (const auto& entry : fs::recursive_directory_iterator(testDir)) {
    std::cout << (fs::is_directory(entry.status()) ? "[目录] " : "[文件] ") 
              << entry.path().string() << std::endl;
}
```

### 6. 路径分解和操作

```cpp
fs::path fullPath = "/home/user/documents/report.pdf";

// 迭代路径组件
for (const auto& component : fullPath) {
    std::cout << "[" << component << "] ";
}

// 绝对路径和相对路径转换
fs::path relative = fs::relative(fullPath, "/home/user");

// 规范化路径
fs::path messyPath = "/home/user/../documents/./report.pdf";
fs::path normalized = fs::canonical(messyPath);

// 检查路径是否存在
std::cout << "路径是否存在: " << (fs::exists(fullPath) ? "是" : "否") << std::endl;
```

### 7. 文件复制和移动

```cpp
// 复制文件
fs::copy_file(srcFile, destFile);

// 移动文件（重命名）
fs::rename(destFile, movedFile);

// 复制目录
fs::copy(srcDir, copyDir, fs::copy_options::recursive);
```

### 8. 实际应用示例

```cpp
// 示例1: 统计目录中的文件数量和总大小
auto countFilesAndSize = [](const fs::path& dirPath) {
    uintmax_t fileCount = 0;
    uintmax_t totalSize = 0;
    
    if (!fs::exists(dirPath) || !fs::is_directory(dirPath)) {
        std::cout << "目录不存在或不是目录!" << std::endl;
        return;
    }
    
    for (const auto& entry : fs::recursive_directory_iterator(dirPath)) {
        if (fs::is_regular_file(entry.status())) {
            ++fileCount;
            totalSize += fs::file_size(entry.path());
        }
    }
    
    std::cout << "目录 " << dirPath << " 统计结果: " << std::endl;
    std::cout << "  文件总数: " << fileCount << std::endl;
    std::cout << "  总大小: " << totalSize << " 字节" << std::endl;
};

// 示例2: 查找特定扩展名的文件
auto findFilesByExtension = [](const fs::path& dirPath, const std::string& extension) {
    std::vector<fs::path> foundFiles;
    
    if (!fs::exists(dirPath) || !fs::is_directory(dirPath)) {
        return foundFiles;
    }
    
    for (const auto& entry : fs::recursive_directory_iterator(dirPath)) {
        if (fs::is_regular_file(entry.status()) && 
            entry.path().extension() == "." + extension) {
            foundFiles.push_back(entry.path());
        }
    }
    
    return foundFiles;
};
```

### 9. 异常处理

```cpp
try {
    // 尝试访问不存在的目录
    fs::directory_iterator nonExistentDir("/path/to/non/existent/directory");
} catch (const fs::filesystem_error& e) {
    std::cout << "捕获到 filesystem_error 异常: " << std::endl;
    std::cout << "  错误码: " << e.code().value() << " (" << e.code().message() << ")" << std::endl;
    std::cout << "  路径1: " << (e.path1().empty() ? "无" : e.path1().string()) << std::endl;
    std::cout << "  路径2: " << (e.path2().empty() ? "无" : e.path2().string()) << std::endl;
} catch (const std::exception& e) {
    std::cout << "捕获到其他异常: " << e.what() << std::endl;
}
```

## 编译运行方法

### 编译命令

```bash
g++ -std=c++17 -Wall -o main main.cpp -lstdc++fs
```

**注意**：在某些编译器版本中（如 GCC 7/8），需要额外链接 `-lstdc++fs` 库。从 GCC 9 开始，`std::filesystem` 已集成到标准库中，不再需要额外链接。

### 运行命令

```bash
./main
```

## 输出示例

```
C++17 std::filesystem 特性演示
==================================

当前平台路径分隔符: '/' 

=== 1. std::filesystem 基本路径操作 ===
当前工作目录: "/home/user/projects/cpp17/std_filesystem"
构建的文件路径: "/home/user/projects/cpp17/std_filesystem/test.txt"
根路径: "/"
相对路径: "home/user/projects/cpp17/std_filesystem/test.txt"
文件名: "test.txt"
扩展名: ".txt"
去掉扩展名的文件名: "test"
修改扩展名后的路径: "/home/user/projects/cpp17/std_filesystem/test.cpp"
转换为字符串: "/home/user/projects/cpp17/std_filesystem/test.txt"
转换为 C 字符串: /home/user/projects/cpp17/std_filesystem/test.txt
是否为绝对路径: 是
是否为相对路径: 否

=== 2. std::filesystem 文件操作 ===
文件创建: 成功
是否为普通文件: 是
文件复制: 成功
文件重命名: 成功
删除原始文件: 成功
删除重命名文件: 成功

=== 3. std::filesystem 目录操作 ===
创建目录: 成功
创建多级目录: 成功
是否为目录: 是
递归删除目录及其内容: 成功

=== 4. std::filesystem 文件状态和属性 ===
文件类型: 普通文件
文件大小: 9 字节
最后修改时间: Mon Oct  9 15:30:45 2023
是否可读: 是
是否可写: 是

=== 5. std::filesystem 目录遍历 ===
非递归遍历目录内容: 
  [目录] subdir1
  [目录] subdir2
  [文件] file1.txt
  [文件] file2.txt

递归遍历目录内容: 
  [目录] /home/user/projects/cpp17/std_filesystem/test_traversal/subdir1
  [文件] /home/user/projects/cpp17/std_filesystem/test_traversal/subdir1/file3.txt
  [目录] /home/user/projects/cpp17/std_filesystem/test_traversal/subdir2
  [文件] /home/user/projects/cpp17/std_filesystem/test_traversal/file1.txt
  [文件] /home/user/projects/cpp17/std_filesystem/test_traversal/file2.txt

=== 6. std::filesystem 路径分解和操作 ===
完整路径: "/home/user/documents/report.pdf"
路径组件: [/][home][user][documents][report.pdf] 
相对于 /home/user 的路径: "documents/report.pdf"
规范化前: "/home/user/../documents/./report.pdf"
规范化后: "/home/documents/report.pdf"
路径是否存在: 否

=== 7. std::filesystem 文件复制和移动 ===
文件复制: 成功
文件移动: 成功
目录复制: 成功

=== 8. std::filesystem 实际应用示例 ===
目录 "/home/user/projects/cpp17/std_filesystem" 统计结果: 
  文件总数: 3
  总大小: 1024 字节

查找当前目录下的 .cpp 文件: 
  main.cpp

=== 9. std::filesystem 异常处理 ===
捕获到 filesystem_error 异常: 
  错误码: 2 (No such file or directory)
  路径1: /path/to/non/existent/directory
  路径2: 无

演示结束！所有操作已完成。
```

## 注意事项

1. **编译器支持**：确保使用支持 C++17 的编译器，如 GCC 7+、Clang 4+ 或 MSVC 2017+。

2. **链接库**：在某些编译器版本中（如 GCC 7/8），需要额外链接 `-lstdc++fs` 库。

3. **异常安全**：`std::filesystem` 操作可能抛出 `filesystem_error` 异常，建议使用 try-catch 块进行处理。

4. **性能考虑**：递归遍历大型目录结构可能会消耗较多资源，应考虑性能影响。

5. **权限问题**：某些操作（如创建文件、删除目录）可能需要特定的权限，操作失败时应检查权限设置。

6. **符号链接**：默认情况下，`recursive_directory_iterator` 会跟随符号链接，可能导致无限循环。可以通过设置 `skip_permission_denied` 和 `follow_directory_symlink` 选项来控制此行为。

7. **路径分隔符**：`std::filesystem` 会自动处理不同平台的路径分隔符，但在硬编码路径时应使用正斜杠（`/`），因为 C++ 标准库会自动将其转换为平台特定的分隔符。

8. **错误处理方式**：`std::filesystem` 提供了两种错误处理方式：异常和错误码。可以通过传递 `std::error_code` 参数来选择错误码方式。

## 总结

`std::filesystem` 是 C++17 引入的重要特性，为 C++ 开发者提供了统一、跨平台的文件系统操作接口。它解决了 C++ 长期以来缺乏标准文件系统支持的问题，使开发者能够以一致的方式处理不同操作系统上的文件系统。通过使用 `std::filesystem`，开发者可以编写更加简洁、安全和可移植的代码。