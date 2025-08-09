cmake_minimum_required(VERSION 3.10)
project(nmealib)

set(CMAKE_C_STANDARD 99)

# 设置库的源文件
set(NMEALIB_SOURCES
    src/context.c
    src/generate.c
    src/generator.c
    src/gmath.c
    src/info.c
    src/parse.c
    src/parser.c
    src/sentence.c
    src/time.c
    src/tok.c
)

# 创建静态库
add_library(nmealib STATIC ${NMEALIB_SOURCES})

# 设置包含目录
target_include_directories(nmealib PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# 设置库版本
set_target_properties(nmealib PROPERTIES
    VERSION 1.0.0
    SOVERSION 1
)

# 配置安装规则
install(TARGETS nmealib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h")
