#include <iostream>
#include <cstddef> // 包含 std::byte
#include <vector>
#include <cstring>
#include <bitset>

// 1. 基本用法和初始化
void basicUsage() {
    std::cout << "=== 1. std::byte 基本用法和初始化 ===\n";
    
    // 默认初始化
    std::byte b1;
    
    // 用整数值初始化 (必须是 constexpr)
    std::byte b2{0x42};
    std::byte b3 = std::byte{0xFF};
    
    // 从整数类型转换
    std::byte b4 = static_cast<std::byte>(100);
    
    // 输出字节值 (需要转换为整数类型)
    std::cout << "b1 的值: " << static_cast<int>(b1) << std::endl;
    std::cout << "b2 的值 (0x42): " << static_cast<int>(b2) << std::endl;
    std::cout << "b3 的值 (0xFF): " << static_cast<int>(b3) << std::endl;
    std::cout << "b4 的值 (100): " << static_cast<int>(b4) << std::endl;
    
    // 使用 bitset 显示二进制表示
    std::cout << "b3 的二进制表示: " << std::bitset<8>(static_cast<unsigned int>(b3)) << std::endl;
    
    std::cout << std::endl;
}

// 2. 按位运算
void bitwiseOperations() {
    std::cout << "=== 2. std::byte 按位运算 ===\n";
    
    std::byte b1{0b10101010};
    std::byte b2{0b01010101};
    std::byte b3{0b11110000};
    
    std::cout << "b1: " << std::bitset<8>(static_cast<unsigned int>(b1)) << std::endl;
    std::cout << "b2: " << std::bitset<8>(static_cast<unsigned int>(b2)) << std::endl;
    std::cout << "b3: " << std::bitset<8>(static_cast<unsigned int>(b3)) << std::endl;
    
    // 按位与
    std::byte andResult = b1 & b2;
    std::cout << "b1 & b2: " << std::bitset<8>(static_cast<unsigned int>(andResult)) << std::endl;
    
    // 按位或
    std::byte orResult = b1 | b2;
    std::cout << "b1 | b2: " << std::bitset<8>(static_cast<unsigned int>(orResult)) << std::endl;
    
    // 按位异或
    std::byte xorResult = b1 ^ b2;
    std::cout << "b1 ^ b2: " << std::bitset<8>(static_cast<unsigned int>(xorResult)) << std::endl;
    
    // 按位取反
    std::byte notResult = ~b1;
    std::cout << "~b1: " << std::bitset<8>(static_cast<unsigned int>(notResult)) << std::endl;
    
    // 左移
    std::byte leftShiftResult = b1 << 2;
    std::cout << "b1 << 2: " << std::bitset<8>(static_cast<unsigned int>(leftShiftResult)) << std::endl;
    
    // 右移
    std::byte rightShiftResult = b1 >> 2;
    std::cout << "b1 >> 2: " << std::bitset<8>(static_cast<unsigned int>(rightShiftResult)) << std::endl;
    
    // 复合赋值运算
    std::byte b4{0b10000000};
    b4 |= std::byte{0b00000001};
    std::cout << "b4 |= 0b00000001: " << std::bitset<8>(static_cast<unsigned int>(b4)) << std::endl;
    
    std::cout << std::endl;
}

// 3. 与其他类型的转换
void typeConversions() {
    std::cout << "=== 3. std::byte 与其他类型的转换 ===\n";
    
    // 1. 与整数类型的转换
    std::cout << "1. 与整数类型的转换: " << std::endl;
    int intValue = 42;
    std::byte b1 = static_cast<std::byte>(intValue);
    int convertedBack = static_cast<int>(b1);
    std::cout << "int 42 -> std::byte -> int: " << convertedBack << std::endl;
    
    unsigned int uintValue = 255;
    std::byte b2 = static_cast<std::byte>(uintValue);
    unsigned int uintConvertedBack = static_cast<unsigned int>(b2);
    std::cout << "unsigned int 255 -> std::byte -> unsigned int: " << uintConvertedBack << std::endl;
    
    // 2. 与 char 类型的转换
    std::cout << "\n2. 与 char 类型的转换: " << std::endl;
    char charValue = 'A'; // ASCII 65
    std::byte b3 = static_cast<std::byte>(charValue);
    char charConvertedBack = static_cast<char>(b3);
    std::cout << "char 'A' -> std::byte -> char: " << charConvertedBack << std::endl;
    
    // 3. 与 void* 和缓冲区的转换
    std::cout << "\n3. 与缓冲区的转换: " << std::endl;
    std::vector<std::byte> buffer(4);
    int data = 0x12345678;
    
    // 将整数复制到字节缓冲区
    std::memcpy(buffer.data(), &data, sizeof(data));
    
    // 查看缓冲区内容
    std::cout << "缓冲区内容 (0x12345678 的字节表示): " << std::endl;
    for (const auto& b : buffer) {
        std::cout << std::hex << std::showbase << static_cast<int>(b) << " ";
    }
    std::cout << std::dec << std::noshowbase << std::endl;
    
    std::cout << std::endl;
}

// 4. 在数组和缓冲区中的使用
void arraysAndBuffers() {
    std::cout << "=== 4. std::byte 在数组和缓冲区中的使用 ===\n";
    
    // 1. 固定大小的字节数组
    std::byte byteArray[4] = {std::byte{0x11}, std::byte{0x22}, std::byte{0x33}, std::byte{0x44}};
    
    std::cout << "字节数组内容: " << std::endl;
    for (const auto& b : byteArray) {
        std::cout << std::hex << std::showbase << static_cast<int>(b) << " ";
    }
    std::cout << std::dec << std::noshowbase << std::endl;
    
    // 2. 动态字节向量
    std::vector<std::byte> byteVector;
    byteVector.reserve(8);
    
    for (int i = 0; i < 8; ++i) {
        byteVector.push_back(static_cast<std::byte>(i * 0x10));
    }
    
    std::cout << "\n字节向量内容: " << std::endl;
    for (size_t i = 0; i < byteVector.size(); ++i) {
        std::cout << std::hex << std::showbase << static_cast<int>(byteVector[i]) << " ";
    }
    std::cout << std::dec << std::noshowbase << std::endl;
    
    // 3. 使用字节缓冲区进行数据操作
    std::vector<std::byte> dataBuffer(16);
    
    // 填充数据
    for (size_t i = 0; i < dataBuffer.size(); ++i) {
        dataBuffer[i] = static_cast<std::byte>(i);
    }
    
    // 修改特定位置的字节
    dataBuffer[5] |= std::byte{0xF0};
    dataBuffer[10] &= std::byte{0x0F};
    
    std::cout << "\n修改后的缓冲区内容: " << std::endl;
    for (size_t i = 0; i < dataBuffer.size(); ++i) {
        std::cout << std::hex << std::showbase << static_cast<int>(dataBuffer[i]) << " ";
        if ((i + 1) % 8 == 0) {
            std::cout << std::endl;
        }
    }
    std::cout << std::dec << std::noshowbase << std::endl;
    
    std::cout << std::endl;
}

// 5. 与传统 char/unsigned char 的比较
void comparisonWithCharTypes() {
    std::cout << "=== 5. std::byte 与传统 char/unsigned char 的比较 ===\n";
    
    std::cout << "类型特点: " << std::endl;
    std::cout << "1. char/unsigned char: 既是整数类型也是字符类型，可以进行算术运算和字符操作\n";
    std::cout << "2. std::byte: 仅用于表示原始字节数据，只能进行按位运算，不能进行算术运算\n";
    
    // 演示 char 的算术运算
    char c1 = 'A';
    char c2 = c1 + 1; // 合法，可以进行算术运算
    std::cout << "\nchar 'A' + 1 = '" << c2 << "' (ASCII 66)" << std::endl;
    
    // 演示 std::byte 不能进行算术运算
    std::byte b1{0x41}; // ASCII 'A'
    // std::byte b2 = b1 + 1; // 编译错误！std::byte 不支持算术运算
    
    // std::byte 只能进行按位运算
    std::byte b2 = b1 | std::byte{0x01}; // 合法，按位运算
    std::cout << "std::byte 0x41 | 0x01 = 0x" << std::hex << static_cast<int>(b2) << std::dec << std::endl;
    
    std::cout << "\n使用建议: " << std::endl;
    std::cout << "- 当需要处理原始字节数据（如二进制文件、网络数据）时，使用 std::byte\n";
    std::cout << "- 当需要处理字符数据时，使用 char\n";
    std::cout << "- 当需要整数运算时，使用 int/unsigned int 等整数类型\n";
    
    std::cout << std::endl;
}

// 6. 实际应用示例
void practicalApplications() {
    std::cout << "=== 6. std::byte 实际应用示例 ===\n";
    
    // 1. 模拟网络数据包
    std::cout << "1. 模拟网络数据包: " << std::endl;
    struct NetworkPacket {
        std::byte header[4];  // 4字节头部
        std::byte payload[16]; // 16字节负载
        std::byte footer[2];   // 2字节尾部
    };
    
    NetworkPacket packet;
    
    // 设置头部信息
    packet.header[0] = std::byte{0x01}; // 版本
    packet.header[1] = std::byte{0x00}; // 保留
    packet.header[2] = std::byte{0x10}; // 负载长度（16字节）
    packet.header[3] = std::byte{0x00}; // 校验和
    
    // 设置负载数据
    for (int i = 0; i < 16; ++i) {
        packet.payload[i] = static_cast<std::byte>(i);
    }
    
    // 设置尾部信息
    packet.footer[0] = std::byte{0xFF};
    packet.footer[1] = std::byte{0xFE};
    
    std::cout << "数据包头部: ";
    for (const auto& b : packet.header) {
        std::cout << std::hex << std::showbase << static_cast<int>(b) << " ";
    }
    std::cout << std::endl;
    
    // 2. 二进制文件处理示例
    std::cout << "\n2. 二进制数据处理示例: " << std::endl;
    
    // 模拟读取二进制数据
    std::vector<std::byte> binaryData = {
        std::byte{0x42}, std::byte{0x4D}, // BMP 文件头
        std::byte{0x36}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // 文件大小
        std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, // 保留
        std::byte{0x36}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}  // 数据偏移量
    };
    
    // 检查文件类型
    if (binaryData.size() >= 2 && 
        binaryData[0] == std::byte{0x42} && binaryData[1] == std::byte{0x4D}) {
        std::cout << "检测到 BMP 文件格式" << std::endl;
    }
    
    // 读取文件大小（小端序）
    unsigned int fileSize = 0;
    for (int i = 0; i < 4; ++i) {
        fileSize |= static_cast<unsigned int>(binaryData[2 + i]) << (i * 8);
    }
    std::cout << "文件大小: " << fileSize << " 字节" << std::endl;
    
    // 3. 位掩码操作
    std::cout << "\n3. 位掩码操作示例: " << std::endl;
    std::byte flags{0b10101010};
    
    // 定义位掩码
    constexpr std::byte FLAG_A{0b00000001};
    constexpr std::byte FLAG_B{0b00000010};
    constexpr std::byte FLAG_C{0b00000100};
    constexpr std::byte FLAG_D{0b10000000};
    
    // 检查标志位
    std::cout << "FLAG_A 已设置: " << ((flags & FLAG_A) != std::byte{0} ? "是" : "否") << std::endl;
    std::cout << "FLAG_B 已设置: " << ((flags & FLAG_B) != std::byte{0} ? "是" : "否") << std::endl;
    std::cout << "FLAG_D 已设置: " << ((flags & FLAG_D) != std::byte{0} ? "是" : "否") << std::endl;
    
    // 设置标志位
    flags |= FLAG_C;
    std::cout << "设置 FLAG_C 后，FLAG_C 已设置: " << ((flags & FLAG_C) != std::byte{0} ? "是" : "否") << std::endl;
    
    // 清除标志位
    flags &= ~FLAG_D;
    std::cout << "清除 FLAG_D 后，FLAG_D 已设置: " << ((flags & FLAG_D) != std::byte{0} ? "是" : "否") << std::endl;
    
    std::cout << std::endl;
}

// 7. 注意事项和最佳实践
void caveatsAndBestPractices() {
    std::cout << "=== 7. std::byte 注意事项和最佳实践 ===\n";
    
    std::cout << "注意事项: " << std::endl;
    
    // 1. std::byte 不支持算术运算
    std::byte b1{0x01};
    // std::byte b2 = b1 + 1; // 编译错误
    // int i = b1;            // 编译错误，需要显式转换
    
    // 2. 必须使用 static_cast 进行类型转换
    int value = static_cast<int>(b1);
    std::byte b2 = static_cast<std::byte>(value);
    
    // 3. std::byte 的大小是 1 字节
    std::cout << "std::byte 的大小: " << sizeof(std::byte) << " 字节" << std::endl;
    
    // 4. std::byte 可以用作模板参数
    std::vector<std::byte> buffer;
    
    std::cout << "\n最佳实践: " << std::endl;
    std::cout << "1. 明确区分原始字节数据和字符/整数数据\n";
    std::cout << "2. 对原始字节数据使用 std::byte，提高类型安全性\n";
    std::cout << "3. 始终使用显式类型转换，避免隐式转换错误\n";
    std::cout << "4. 在处理二进制数据时，使用 std::byte 使代码更清晰易读\n";
    std::cout << "5. 结合位掩码使用 std::byte 进行标志位操作\n";
    
    std::cout << std::endl;
}

int main() {
    std::cout << "C++17 std::byte 特性演示\n";
    std::cout << "==================================\n\n";
    
    basicUsage();
    bitwiseOperations();
    typeConversions();
    arraysAndBuffers();
    comparisonWithCharTypes();
    practicalApplications();
    caveatsAndBestPractices();
    
    std::cout << "演示结束！std::byte 提供了类型安全的原始字节数据处理方式。\n";
    return 0;
}