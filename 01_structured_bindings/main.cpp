#include <iostream>
#include <tuple>
#include <array>
#include <map>

// 定义一个结构体
struct Point {
    int x;
    int y;
};

int main() {
    // 1. 结构体的结构化绑定
    Point p = {10, 20};
    auto [x, y] = p;
    std::cout << "Point: x = " << x << ", y = " << y << std::endl;

    // 2. 元组的结构化绑定
    auto tuple = std::make_tuple("Hello", 42, 3.14);
    auto [str, num, pi] = tuple;
    std::cout << "Tuple: str = " << str << ", num = " << num << ", pi = " << pi << std::endl;

    // 3. 数组的结构化绑定
    std::array<int, 3> arr = {1, 2, 3};
    auto [a, b, c] = arr;
    std::cout << "Array: a = " << a << ", b = " << b << ", c = " << c << std::endl;

    // 4. map迭代器的结构化绑定
    std::map<std::string, int> myMap = {
        {"apple", 10},
        {"banana", 20},
        {"orange", 30}
    };

    std::cout << "Map elements: " << std::endl;
    for (const auto& [key, value] : myMap) {
        std::cout << key << ": " << value << std::endl;
    }

    // 5. 引用和结构化绑定
    auto& [refX, refY] = p;
    refX = 100;
    refY = 200;
    std::cout << "Modified Point: x = " << p.x << ", y = " << p.y << std::endl;

    return 0;
}