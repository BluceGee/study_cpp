#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cctype>

// C++17兼容的starts_with实现
template<typename CharT, typename Traits = std::char_traits<CharT>, typename Allocator = std::allocator<CharT>>
bool starts_with(const std::basic_string<CharT, Traits, Allocator>& str, const std::basic_string<CharT, Traits, Allocator>& prefix) {
    return str.size() >= prefix.size() && str.compare(0, prefix.size(), prefix) == 0;
}

template<typename CharT, typename Traits = std::char_traits<CharT>, typename Allocator = std::allocator<CharT>>
bool starts_with(const std::basic_string<CharT, Traits, Allocator>& str, const CharT* prefix) {
    return starts_with(str, std::basic_string<CharT, Traits, Allocator>(prefix));
}

template<typename CharT, typename Traits = std::char_traits<CharT>, typename Allocator = std::allocator<CharT>>
bool starts_with(const std::basic_string<CharT, Traits, Allocator>& str, CharT prefix) {
    return !str.empty() && str.front() == prefix;
}

// C++17兼容的ends_with实现
template<typename CharT, typename Traits = std::char_traits<CharT>, typename Allocator = std::allocator<CharT>>
bool ends_with(const std::basic_string<CharT, Traits, Allocator>& str, const std::basic_string<CharT, Traits, Allocator>& suffix) {
    return str.size() >= suffix.size() && str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
}

template<typename CharT, typename Traits = std::char_traits<CharT>, typename Allocator = std::allocator<CharT>>
bool ends_with(const std::basic_string<CharT, Traits, Allocator>& str, const CharT* suffix) {
    return ends_with(str, std::basic_string<CharT, Traits, Allocator>(suffix));
}

template<typename CharT, typename Traits = std::char_traits<CharT>, typename Allocator = std::allocator<CharT>>
bool ends_with(const std::basic_string<CharT, Traits, Allocator>& str, CharT suffix) {
    return !str.empty() && str.back() == suffix;
}

// 为string_view添加支持
template<typename CharT, typename Traits = std::char_traits<CharT>>
bool starts_with(const std::basic_string<CharT, Traits>& str, std::basic_string_view<CharT, Traits> prefix) {
    return str.size() >= prefix.size() && str.compare(0, prefix.size(), prefix.data(), prefix.size()) == 0;
}

template<typename CharT, typename Traits = std::char_traits<CharT>>
bool ends_with(const std::basic_string<CharT, Traits>& str, std::basic_string_view<CharT, Traits> suffix) {
    return str.size() >= suffix.size() && str.compare(str.size() - suffix.size(), suffix.size(), suffix.data(), suffix.size()) == 0;
}

// 1. 基本的starts_with和ends_with使用示例
void basic_string_methods_example() {
    std::cout << "\n1. 基本的starts_with和ends_with使用示例\n";
    std::cout << "----------------------------------------\n";
    
    std::string text = "Hello, C++17 World!";
    
    // 使用starts_with检查前缀
    bool starts_with_hello = starts_with(text, "Hello");
    std::cout << "\"Hello, C++17 World!\" starts_with \"Hello\" : " << std::boolalpha << starts_with_hello << std::endl;
    
    // 使用ends_with检查后缀
    bool ends_with_world = ends_with(text, "World!");
    std::cout << "\"Hello, C++17 World!\" ends_with \"World!\" : " << std::boolalpha << ends_with_world << std::endl;
}

// 2. 与字符串字面量一起使用
void with_string_literals() {
    std::cout << "\n2. 与字符串字面量一起使用\n";
    std::cout << "--------------------------\n";
    
    std::string filename = "document.txt";
    
    // 检查文件扩展名
    if (ends_with(filename, ".txt")) {
        std::cout << filename << " 是文本文件\n";
    } else if (ends_with(filename, ".cpp")) {
        std::cout << filename << " 是C++源文件\n";
    } else {
        std::cout << filename << " 是其他类型文件\n";
    }
    
    // 检查URL协议
    std::string url = "https://www.example.com";
    if (starts_with(url, "http://")) {
        std::cout << url << " 使用HTTP协议\n";
    } else if (starts_with(url, "https://")) {
        std::cout << url << " 使用HTTPS协议\n";
    }
}

// 3. 与单个字符一起使用
void with_single_characters() {
    std::cout << "\n3. 与单个字符一起使用\n";
    std::cout << "---------------------\n";
    
    std::string text = "Hello World!";
    
    // 检查是否以特定字符开头
    bool starts_with_h = starts_with(text, 'H');
    std::cout << "\"Hello World!\" starts_with 'H' : " << std::boolalpha << starts_with_h << std::endl;
    
    // 检查是否以特定字符结尾
    bool ends_with_exclamation = ends_with(text, '!');
    std::cout << "\"Hello World!\" ends_with '!' : " << std::boolalpha << ends_with_exclamation << std::endl;
    
    // 实际应用：检查行是否以注释符开头
    std::string code_line = "// This is a comment";
    if (starts_with(code_line, '/')) {
        std::cout << "代码行以注释开头\n";
    }
}

// 4. 与std::string_view一起使用
void with_string_view() {
    std::cout << "\n4. 与std::string_view一起使用\n";
    std::cout << "----------------------------\n";
    
    std::string text = "C++17 introduces many new features";
    std::string_view prefix = "C++17";
    std::string_view suffix = "features";
    
    bool starts_with_prefix = starts_with(text, prefix);
    bool ends_with_suffix = ends_with(text, suffix);
    
    std::cout << "\"C++17 introduces many new features\" starts_with \"C++17\" : " 
              << std::boolalpha << starts_with_prefix << std::endl;
    std::cout << "\"C++17 introduces many new features\" ends_with \"features\" : " 
              << std::boolalpha << ends_with_suffix << std::endl;
}

// 5. 实际应用示例：文件过滤
void file_filter_example() {
    std::cout << "\n5. 实际应用示例：文件过滤\n";
    std::cout << "------------------------\n";
    
    std::vector<std::string> filenames = {
        "document.txt",
        "image.jpg",
        "program.cpp",
        "data.csv",
        "style.css",
        "script.js",
        "archive.zip"
    };
    
    // 过滤出所有文本文件（.txt, .cpp, .css, .js）
    std::cout << "文本文件: \n";
    for (const auto& filename : filenames) {
        if (ends_with(filename, ".txt") || ends_with(filename, ".cpp") || 
            ends_with(filename, ".css") || ends_with(filename, ".js")) {
            std::cout << "  - " << filename << std::endl;
        }
    }
    
    // 过滤出所有图片文件
    std::cout << "\n图片文件: \n";
    for (const auto& filename : filenames) {
        if (ends_with(filename, ".jpg") || ends_with(filename, ".png") || 
            ends_with(filename, ".gif")) {
            std::cout << "  - " << filename << std::endl;
        }
    }
}

// 6. 性能比较：新方法 vs 传统方法
void performance_comparison() {
    std::cout << "\n6. 性能比较：新方法 vs 传统方法\n";
    std::cout << "--------------------------------\n";
    
    std::string text = "This is a very long string that we'll use for performance testing. " 
                      "We'll check how efficient starts_with and ends_with are compared to traditional methods.";
    
    const std::string prefix = "This is";
    const std::string suffix = "traditional methods.";
    
    const int iterations = 1000000;
    
    // 测试starts_with的性能
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        starts_with(text, prefix);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration_new_start = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    // 测试传统方法的性能（使用substr和比较）
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        text.substr(0, prefix.size()) == prefix;
    }
    end = std::chrono::high_resolution_clock::now();
    auto duration_traditional_start = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    // 测试ends_with的性能
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        ends_with(text, suffix);
    }
    end = std::chrono::high_resolution_clock::now();
    auto duration_new_end = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    // 测试传统方法的性能
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        text.substr(text.size() - suffix.size()) == suffix;
    }
    end = std::chrono::high_resolution_clock::now();
    auto duration_traditional_end = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    std::cout << "1,000,000次迭代的性能比较：\n";
    std::cout << "starts_with新方法: " << duration_new_start << " 微秒\n";
    std::cout << "starts_with传统方法: " << duration_traditional_start << " 微秒\n";
    std::cout << "ends_with新方法: " << duration_new_end << " 微秒\n";
    std::cout << "ends_with传统方法: " << duration_traditional_end << " 微秒\n";
    std::cout << "新方法性能提升: ~" << (duration_traditional_start / duration_new_start) << "x（starts_with）\n";
    std::cout << "新方法性能提升: ~" << (duration_traditional_end / duration_new_end) << "x（ends_with）\n";
}

// 7. 区分大小写和不区分大小写的比较
void case_sensitivity_example() {
    std::cout << "\n7. 区分大小写和不区分大小写的比较\n";
    std::cout << "----------------------------------\n";
    
    std::string filename = "README.md";
    
    // 默认是区分大小写的
    std::cout << "区分大小写比较: \n";
    std::cout << "\"README.md\" starts_with \"readme\" : " 
              << std::boolalpha << starts_with(filename, "readme") << std::endl;
    
    // 实现不区分大小写的比较
    auto starts_with_case_insensitive = [](const std::string& str, std::string_view prefix) {
        if (prefix.size() > str.size()) return false;
        
        for (size_t i = 0; i < prefix.size(); ++i) {
            if (std::tolower(static_cast<unsigned char>(str[i])) != 
                std::tolower(static_cast<unsigned char>(prefix[i]))) {
                return false;
            }
        }
        return true;
    };
    
    std::cout << "不区分大小写比较: \n";
    std::cout << "\"README.md\" starts_with \"readme\" (忽略大小写): " 
              << std::boolalpha << starts_with_case_insensitive(filename, "readme") << std::endl;
}

// 8. 空字符串处理
void empty_string_handling() {
    std::cout << "\n8. 空字符串处理\n";
    std::cout << "----------------\n";
    
    std::string text = "Hello World";
    std::string empty_str = "";
    
    // 检查空字符串前缀
    std::cout << "\"Hello World\" starts_with 空字符串 : " 
              << std::boolalpha << starts_with(text, empty_str) << std::endl;
    
    // 检查空字符串后缀
    std::cout << "\"Hello World\" ends_with 空字符串 : " 
              << std::boolalpha << ends_with(text, empty_str) << std::endl;
    
    // 空字符串检查其他字符串
    std::cout << "空字符串 starts_with \"Hello\" : " 
              << std::boolalpha << starts_with(empty_str, "Hello") << std::endl;
    
    std::cout << "空字符串 ends_with \"Hello\" : " 
              << std::boolalpha << ends_with(empty_str, "Hello") << std::endl;
    
    // 空字符串检查空字符串
    std::cout << "空字符串 starts_with 空字符串 : " 
              << std::boolalpha << starts_with(empty_str, empty_str) << std::endl;
    
    std::cout << "空字符串 ends_with 空字符串 : " 
              << std::boolalpha << ends_with(empty_str, empty_str) << std::endl;
}

// 9. 与std::string_view的组合使用
void combine_with_string_view() {
    std::cout << "\n9. 与std::string_view的组合使用\n";
    std::cout << "-------------------------------\n";
    
    std::string full_text = "The quick brown fox jumps over the lazy dog";
    
    // 使用string_view分割字符串
    size_t pos = full_text.find(' ');
    if (pos != std::string::npos) {
        std::string_view first_word(full_text.data(), pos);
        
        // 检查字符串是否以该string_view开头
        if (starts_with(full_text, first_word)) {
            std::cout << "第一个单词是 \"" << first_word << "\"，字符串确实以它开头\n";
        }
    }
    
    // 另一个例子：检查多个前缀
    std::vector<std::string_view> prefixes = {"The", "A", "An"};
    
    for (const auto& prefix : prefixes) {
        if (starts_with(full_text, prefix)) {
            std::cout << "字符串以 \"" << prefix << "\" 开头\n";
            break;
        }
    }
}

// 10. 实际应用：URL路由
void url_routing_example() {
    std::cout << "\n10. 实际应用：URL路由\n";
    std::cout << "----------------------\n";
    
    struct Route {
        std::string path;
        std::string handler;
    };
    
    std::vector<Route> routes = {
        {"/api/users", "UserController"},
        {"/api/products", "ProductController"},
        {"/admin", "AdminController"},
        {"/", "HomeController"}
    };
    
    // 要匹配的URL
    std::vector<std::string> urls = {
        "/api/users/123",
        "/api/products",
        "/admin/dashboard",
        "/about",
        "/"
    };
    
    // 为每个URL找到合适的路由
    for (const auto& url : urls) {
        std::cout << "URL: \"" << url << "\" -> 路由到: ";
        
        bool matched = false;
        for (const auto& route : routes) {
            if (url == route.path || starts_with(url, route.path + "/")) {
                std::cout << route.handler << std::endl;
                matched = true;
                break;
            }
        }
        
        if (!matched) {
            std::cout << "NotFoundController" << std::endl;
        }
    }
}

// 11. 文件路径处理
void file_path_handling() {
    std::cout << "\n11. 文件路径处理\n";
    std::cout << "----------------\n";
    
    std::vector<std::string> file_paths = {
        "/home/user/documents/report.txt",
        "/usr/bin/gcc",
        "C:\\Program Files\\Application\\app.exe",
        "image.png"
    };
    
    // 检查文件是否在特定目录
    std::cout << "位于 /home/user/documents 目录的文件: \n";
    for (const auto& path : file_paths) {
        if (starts_with(path, "/home/user/documents")) {
            std::cout << "  - " << path << std::endl;
        }
    }
    
    // 检查文件扩展名
    std::cout << "\n图片文件: \n";
    for (const auto& path : file_paths) {
        if (ends_with(path, ".png") || ends_with(path, ".jpg") || ends_with(path, ".jpeg")) {
            std::cout << "  - " << path << std::endl;
        }
    }
}

// 12. 结合其他字符串操作
void combine_with_other_operations() {
    std::cout << "\n12. 结合其他字符串操作\n";
    std::cout << "----------------------\n";
    
    // 处理用户输入的命令
    std::vector<std::string> commands = {
        "add 10 20",
        "subtract 50 15",
        "multiply 8 7",
        "divide 100 4",
        "help",
        "exit"
    };
    
    for (const auto& cmd : commands) {
        std::cout << "命令: \"" << cmd << "\" -> 类型: ";
        
        if (starts_with(cmd, "add")) {
            std::cout << "加法命令\n";
        } else if (starts_with(cmd, "subtract")) {
            std::cout << "减法命令\n";
        } else if (starts_with(cmd, "multiply")) {
            std::cout << "乘法命令\n";
        } else if (starts_with(cmd, "divide")) {
            std::cout << "除法命令\n";
        } else if (cmd == "help" || cmd == "exit") {
            std::cout << "控制命令\n";
        } else {
            std::cout << "未知命令\n";
        }
    }
}

int main() {
    std::cout << "C++17 std::string 新方法 (starts_with/ends_with) 示例\n";
    std::cout << "====================================================\n";
    
    // 调用所有示例函数
    basic_string_methods_example();
    with_string_literals();
    with_single_characters();
    with_string_view();
    file_filter_example();
    performance_comparison();
    case_sensitivity_example();
    empty_string_handling();
    combine_with_string_view();
    url_routing_example();
    file_path_handling();
    combine_with_other_operations();
    
    std::cout << "\n====================================================\n";
    std::cout << "所有示例演示完成！\n";
    
    return 0;
}