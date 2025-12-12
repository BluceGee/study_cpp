#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <chrono>
#include <fstream>

namespace fs = std::filesystem;

// 1. 基本路径操作
void basicPathOperations() {
    std::cout << "=== 1. std::filesystem 基本路径操作 ===\n";
    
    // 创建路径对象
    fs::path currentPath = fs::current_path();
    std::cout << "当前工作目录: " << currentPath << std::endl;
    
    // 构建路径
    fs::path filePath = currentPath / "test.txt";
    std::cout << "构建的文件路径: " << filePath << std::endl;
    
    // 路径组件
    std::cout << "根路径: " << filePath.root_path() << std::endl;
    std::cout << "相对路径: " << filePath.relative_path() << std::endl;
    std::cout << "文件名: " << filePath.filename() << std::endl;
    std::cout << "扩展名: " << filePath.extension() << std::endl;
    std::cout << "去掉扩展名的文件名: " << filePath.stem() << std::endl;
    
    // 路径修改
    fs::path modifiedPath = filePath;
    modifiedPath.replace_extension(".cpp");
    std::cout << "修改扩展名后的路径: " << modifiedPath << std::endl;
    
    // 路径转换
    std::string strPath = filePath.string();
    std::cout << "转换为字符串: " << strPath << std::endl;
    
    const char* cstrPath = filePath.c_str();
    std::cout << "转换为 C 字符串: " << cstrPath << std::endl;
    
    // 检查路径属性
    std::cout << "是否为绝对路径: " << (filePath.is_absolute() ? "是" : "否") << std::endl;
    std::cout << "是否为相对路径: " << (filePath.is_relative() ? "是" : "否") << std::endl;
    
    std::cout << std::endl;
}

// 2. 文件操作
void fileOperations() {
    std::cout << "=== 2. std::filesystem 文件操作 ===\n";
    
    fs::path testFile = fs::current_path() / "test_file.txt";
    fs::path anotherFile = fs::current_path() / "another_file.txt";
    
    // 创建文件
    std::ofstream(testFile.string()); // 创建空文件
    std::cout << "文件创建: " << (fs::exists(testFile) ? "成功" : "失败") << std::endl;
    
    // 检查文件类型
    std::cout << "是否为普通文件: " << (fs::is_regular_file(testFile) ? "是" : "否") << std::endl;
    
    // 复制文件
    fs::copy_file(testFile, anotherFile, fs::copy_options::overwrite_existing);
    std::cout << "文件复制: " << (fs::exists(anotherFile) ? "成功" : "失败") << std::endl;
    
    // 重命名文件
    fs::path renamedFile = fs::current_path() / "renamed_file.txt";
    fs::rename(anotherFile, renamedFile);
    std::cout << "文件重命名: " << (fs::exists(renamedFile) ? "成功" : "失败") << std::endl;
    
    // 删除文件
    fs::remove(testFile);
    std::cout << "删除原始文件: " << (!fs::exists(testFile) ? "成功" : "失败") << std::endl;
    
    fs::remove(renamedFile);
    std::cout << "删除重命名文件: " << (!fs::exists(renamedFile) ? "成功" : "失败") << std::endl;
    
    std::cout << std::endl;
}

// 3. 目录操作
void directoryOperations() {
    std::cout << "=== 3. std::filesystem 目录操作 ===\n";
    
    fs::path testDir = fs::current_path() / "test_directory";
    fs::path subDir = testDir / "sub_directory";
    
    // 创建目录
    bool created = fs::create_directory(testDir);
    std::cout << "创建目录: " << (created ? "成功" : "失败") << std::endl;
    
    // 创建多级目录
    created = fs::create_directories(subDir);
    std::cout << "创建多级目录: " << (created ? "成功" : "失败") << std::endl;
    
    // 检查目录类型
    std::cout << "是否为目录: " << (fs::is_directory(testDir) ? "是" : "否") << std::endl;
    
    // 创建子目录中的文件
    fs::path fileInSubDir = subDir / "file_in_subdir.txt";
    std::ofstream(fileInSubDir.string());
    
    // 删除空目录
    // fs::remove(subDir); // 失败，因为目录不为空
    // std::cout << "删除非空目录: " << (!fs::exists(subDir) ? "成功" : "失败") << std::endl;
    
    // 删除非空目录（递归删除）
    fs::remove_all(testDir);
    std::cout << "递归删除目录及其内容: " << (!fs::exists(testDir) ? "成功" : "失败") << std::endl;
    
    std::cout << std::endl;
}

// 4. 文件状态和属性
void fileStatusAndAttributes() {
    std::cout << "=== 4. std::filesystem 文件状态和属性 ===\n";
    
    // 创建测试文件
    fs::path testFile = fs::current_path() / "test_status.txt";
    std::ofstream(testFile.string()) << "测试内容";
    
    // 获取文件状态
    fs::file_status status = fs::status(testFile);
    
    // 文件类型
    std::cout << "文件类型: ";
    if (fs::is_regular_file(status)) {
        std::cout << "普通文件" << std::endl;
    } else if (fs::is_directory(status)) {
        std::cout << "目录" << std::endl;
    } else if (fs::is_symlink(status)) {
        std::cout << "符号链接" << std::endl;
    } else {
        std::cout << "其他类型" << std::endl;
    }
    
    // 文件大小
    uintmax_t size = fs::file_size(testFile);
    std::cout << "文件大小: " << size << " 字节" << std::endl;
    
    // 最后修改时间
    auto ftime = fs::last_write_time(testFile);
    // 转换为系统时钟时间点
    auto sys_time = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
        ftime - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
    
    // 转换为可打印的时间
    std::time_t time = std::chrono::system_clock::to_time_t(sys_time);
    std::cout << "最后修改时间: " << std::ctime(&time);
    
    // 权限检查（注意：权限在不同操作系统上表现可能不同）
    std::cout << "是否可读: " << ((status.permissions() & fs::perms::owner_read) != fs::perms::none ? "是" : "否") << std::endl;
    std::cout << "是否可写: " << ((status.permissions() & fs::perms::owner_write) != fs::perms::none ? "是" : "否") << std::endl;
    
    // 清理
    fs::remove(testFile);
    
    std::cout << std::endl;
}

// 5. 目录遍历
void directoryTraversal() {
    std::cout << "=== 5. std::filesystem 目录遍历 ===\n";
    
    // 创建测试目录结构
    fs::path testDir = fs::current_path() / "test_traversal";
    fs::create_directories(testDir / "subdir1");
    fs::create_directories(testDir / "subdir2");
    
    // 创建测试文件
    std::ofstream(testDir / "file1.txt") << "内容1";
    std::ofstream(testDir / "file2.txt") << "内容2";
    std::ofstream(testDir / "subdir1" / "file3.txt") << "内容3";
    
    // 1. 非递归遍历（仅当前目录）
    std::cout << "非递归遍历目录内容: " << std::endl;
    for (const auto& entry : fs::directory_iterator(testDir)) {
        std::cout << "  " << (fs::is_directory(entry.status()) ? "[目录] " : "[文件] ") 
                  << entry.path().filename() << std::endl;
    }
    
    // 2. 递归遍历（包含子目录）
    std::cout << "\n递归遍历目录内容: " << std::endl;
    for (const auto& entry : fs::recursive_directory_iterator(testDir)) {
        std::cout << "  " << (fs::is_directory(entry.status()) ? "[目录] " : "[文件] ") 
                  << entry.path().string() << std::endl;
    }
    
    // 清理
    fs::remove_all(testDir);
    
    std::cout << std::endl;
}

// 6. 路径分解和操作
void pathDecomposition() {
    std::cout << "=== 6. std::filesystem 路径分解和操作 ===\n";
    
    fs::path fullPath = "/home/user/documents/report.pdf";
    
    std::cout << "完整路径: " << fullPath << std::endl;
    
    // 迭代路径组件
    std::cout << "路径组件: ";
    for (const auto& component : fullPath) {
        std::cout << "[" << component << "] ";
    }
    std::cout << std::endl;
    
    // 绝对路径和相对路径转换
    fs::path relative = fs::relative(fullPath, "/home/user");
    std::cout << "相对于 /home/user 的路径: " << relative << std::endl;
    
    // 规范化路径
    fs::path messyPath = "/home/user/../documents/./report.pdf";
    fs::path normalized = fs::canonical(messyPath);
    std::cout << "规范化前: " << messyPath << std::endl;
    std::cout << "规范化后: " << normalized << std::endl;
    
    // 检查路径是否存在
    std::cout << "路径是否存在: " << (fs::exists(fullPath) ? "是" : "否") << std::endl;
    
    std::cout << std::endl;
}

// 7. 文件复制和移动
void fileCopyAndMove() {
    std::cout << "=== 7. std::filesystem 文件复制和移动 ===\n";
    
    // 创建测试目录和文件
    fs::path srcDir = fs::current_path() / "src_dir";
    fs::path destDir = fs::current_path() / "dest_dir";
    fs::create_directory(srcDir);
    
    // 创建测试文件
    fs::path srcFile = srcDir / "source.txt";
    std::ofstream(srcFile.string()) << "这是源文件的内容";
    
    // 复制文件
    fs::path destFile = destDir / "destination.txt";
    fs::create_directory(destDir);
    fs::copy_file(srcFile, destFile);
    std::cout << "文件复制: " << (fs::exists(destFile) ? "成功" : "失败") << std::endl;
    
    // 移动文件（重命名）
    fs::path movedFile = destDir / "moved.txt";
    fs::rename(destFile, movedFile);
    std::cout << "文件移动: " << (fs::exists(movedFile) ? "成功" : "失败") << std::endl;
    
    // 复制目录
    fs::path copyDir = fs::current_path() / "copy_dir";
    fs::copy(srcDir, copyDir, fs::copy_options::recursive);
    std::cout << "目录复制: " << (fs::exists(copyDir / "source.txt") ? "成功" : "失败") << std::endl;
    
    // 清理
    fs::remove_all(srcDir);
    fs::remove_all(destDir);
    fs::remove_all(copyDir);
    
    std::cout << std::endl;
}

// 8. 实际应用示例
void practicalApplications() {
    std::cout << "=== 8. std::filesystem 实际应用示例 ===\n";
    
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
    
    // 测试示例1: 统计当前目录
    countFilesAndSize(fs::current_path());
    
    // 测试示例2: 查找当前目录下的 .cpp 文件
    std::cout << "\n查找当前目录下的 .cpp 文件: " << std::endl;
    auto cppFiles = findFilesByExtension(fs::current_path(), "cpp");
    for (const auto& file : cppFiles) {
        std::cout << "  " << file.filename() << std::endl;
    }
    
    std::cout << std::endl;
}

// 9. 异常处理
void exceptionHandling() {
    std::cout << "=== 9. std::filesystem 异常处理 ===\n";
    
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
    
    std::cout << std::endl;
}

int main() {
    std::cout << "C++17 std::filesystem 特性演示\n";
    std::cout << "==================================\n\n";
    
    // 显示当前平台的路径分隔符
    std::cout << "当前平台路径分隔符: '" << fs::path::preferred_separator << "'" << std::endl;
    std::cout << std::endl;
    
    try {
        basicPathOperations();
        fileOperations();
        directoryOperations();
        fileStatusAndAttributes();
        directoryTraversal();
        pathDecomposition();
        fileCopyAndMove();
        practicalApplications();
        exceptionHandling();
    } catch (const std::exception& e) {
        std::cerr << "程序异常终止: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "演示结束！所有操作已完成。\n";
    return 0;
}