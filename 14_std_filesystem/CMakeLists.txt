cmake_minimum_required(VERSION 3.10)
project(StdFilesystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(std_filesystem_example main.cpp)

# 链接filesystem库（对于某些编译器版本需要）
if(CMAKE_COMPILER_IS_GNUCXX AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(std_filesystem_example stdc++fs)
endif()