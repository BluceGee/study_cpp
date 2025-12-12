#include <iostream>
#include <string>
#include <vector>

// 1. 传统的嵌套命名空间写法（C++17之前）
namespace Traditional {
    namespace First {
        namespace Second {
            namespace Third {
                int traditional_nested_value = 42;
                
                void traditional_nested_function() {
                    std::cout << "Traditional nested namespace function" << std::endl;
                }
            }
        }
    }
}

// 2. C++17的嵌套命名空间新语法
namespace New::First::Second::Third {
    int new_nested_value = 100;
    
    void new_nested_function() {
        std::cout << "C++17 new nested namespace function" << std::endl;
    }
}

// 3. 不同层级的嵌套命名空间
namespace Company {
    std::string company_name = "TechCorp";
    
    namespace Department {
        namespace Engineering {
            int engineer_count = 50;
            
            void develop_product() {
                std::cout << "Developing product at " << Company::company_name << std::endl;
            }
        }
        
        namespace Marketing {
            int marketer_count = 20;
            
            void promote_product() {
                std::cout << "Promoting product at " << Company::company_name << std::endl;
            }
        }
    }
    
    // 4. C++17语法与传统语法混合使用
    namespace Tools::Utilities {
        void debug() {
            std::cout << "Debugging at " << company_name << std::endl;
        }
    }
}

// 5. 嵌套命名空间与using声明
namespace Library {
    namespace Containers {
        namespace Sequential {
            template <typename T>
            class Vector {
            private:
                std::vector<T> data;
            public:
                void push_back(const T& value) {
                    data.push_back(value);
                }
                
                void print() const {
                    for (const auto& item : data) {
                        std::cout << item << " ";
                    }
                    std::cout << std::endl;
                }
            };
        }
        
        namespace Associative {
            template <typename K, typename V>
            class Map {
            private:
                std::vector<std::pair<K, V>> data;
            public:
                void insert(const K& key, const V& value) {
                    data.emplace_back(key, value);
                }
                
                void print() const {
                    for (const auto& [key, value] : data) {
                        std::cout << "{" << key << ": " << value << "}" << " ";
                    }
                    std::cout << std::endl;
                }
            };
        }
    }
}

// 6. 使用C++17语法定义内联命名空间
namespace Version {
    inline namespace V1 {
        int version = 1;
        
        void func() {
            std::cout << "Version 1 function" << std::endl;
        }
    }
    
    // 可以在后面添加新版本，保持向后兼容
    // inline namespace V2 {
    //     int version = 2;
    //     
    //     void func() {
    //         std::cout << "Version 2 function" << std::endl;
    //     }
    // }
}

// 7. 嵌套命名空间与类的结合
class Application {
public:
    // 类的静态成员作为配置
    static int timeout;
    static std::string host;
    
    enum class State { Running, Stopped, Error };
    
    Application() : state(State::Stopped) {
    }
    
    void start() {
        state = State::Running;
        std::cout << "Application started on " << host << ", timeout: " << timeout << std::endl;
    }
    
    State getState() const {
        return state;
    }
    
private:
    State state;
};

// 初始化静态成员
int Application::timeout = 30;
std::string Application::host = "localhost";

int main() {
    std::cout << "1. 传统嵌套命名空间访问：" << std::endl;
    std::cout << Traditional::First::Second::Third::traditional_nested_value << std::endl;
    Traditional::First::Second::Third::traditional_nested_function();

    std::cout << "\n2. C++17新语法嵌套命名空间访问：" << std::endl;
    std::cout << New::First::Second::Third::new_nested_value << std::endl;
    New::First::Second::Third::new_nested_function();

    std::cout << "\n3. 公司部门嵌套命名空间：" << std::endl;
    std::cout << "公司名称: " << Company::company_name << std::endl;
    std::cout << "工程师数量: " << Company::Department::Engineering::engineer_count << std::endl;
    std::cout << "营销人员数量: " << Company::Department::Marketing::marketer_count << std::endl;
    Company::Department::Engineering::develop_product();
    Company::Department::Marketing::promote_product();
    Company::Tools::Utilities::debug();

    std::cout << "\n4. 库容器嵌套命名空间：" << std::endl;
    // 使用using声明简化访问
    using Library::Containers::Sequential::Vector;
    using Library::Containers::Associative::Map;
    
    Vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    std::cout << "Vector内容: ";
    vec.print();
    
    Map<std::string, int> map;
    map.insert("apple", 10);
    map.insert("banana", 20);
    map.insert("cherry", 30);
    std::cout << "Map内容: ";
    map.print();

    std::cout << "\n5. 内联嵌套命名空间：" << std::endl;
    std::cout << "版本: " << Version::version << std::endl;
    Version::func();
    
    // 由于是内联命名空间，也可以直接访问
    std::cout << "直接访问内联命名空间版本: " << Version::V1::version << std::endl;

    std::cout << "\n6. 类内部嵌套命名空间：" << std::endl;
    Application app;
    app.start();
    
    // 修改类的静态成员
    Application::timeout = 60;
    Application::host = "example.com";
    
    std::cout << "修改后的配置 - Host: " << Application::host 
              << ", Timeout: " << Application::timeout << std::endl;

    std::cout << "\n7. 命名空间别名：" << std::endl;
    // 使用别名简化长命名空间
    namespace Eng = Company::Department::Engineering;
    namespace Mkt = Company::Department::Marketing;
    
    std::cout << "工程师数量(别名): " << Eng::engineer_count << std::endl;
    std::cout << "营销人员数量(别名): " << Mkt::marketer_count << std::endl;
    Eng::develop_product();
    Mkt::promote_product();

    return 0;
}