cmake_minimum_required(VERSION 3.10)
project(nmeademo)

set(CMAKE_C_STANDARD 99)

# 添加子目录中的 nmealib 库
add_subdirectory(src/nmealib)

# 添加可执行文件
add_executable(nmeademo src/main.c)

target_link_libraries(nmeademo nmealib)

target_include_directories(nmeademo PRIVATE src/nmealib/include)


