cmake_minimum_required(VERSION 3.16)

project(class_03 LANGUAGES CXX)

# 生成 compile_commands.json，方便 VS Code / clangd 等工具解析头文件路径
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 源文件要列全：main.cpp + src/MarkerManager.cpp。
add_executable(class_03
    main.cpp
    src/MarkerManager.cpp
)

# 头文件目录。
target_include_directories(class_03 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# 编译警告；MSVC 额外用 /utf-8 保证中文字符串正确编译。
if(MSVC)
    target_compile_options(class_03 PRIVATE /W4 /utf-8)
else()
    target_compile_options(class_03 PRIVATE -Wall -Wextra -Wpedantic)
endif()
