cmake_minimum_required(VERSION 3.14)
project(business_log_example)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加 spdlog 库
# 方式1: 如果 spdlog 已经安装到系统中
# find_package(spdlog REQUIRED)

# 方式2: 使用上级目录的 spdlog 源码（推荐）
add_subdirectory(.. spdlog_build)

# 创建业务日志库
add_library(business_log 
    business_log_manager.cpp
    business_log_manager.h
)

target_link_libraries(business_log PUBLIC spdlog::spdlog)

# 创建示例可执行文件
add_executable(business_log_example example.cpp)

target_link_libraries(business_log_example PRIVATE business_log)

# 设置输出目录
set_target_properties(business_log_example PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 安装规则（可选）
install(TARGETS business_log business_log_example
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES business_log_manager.h
    DESTINATION include/business_log
)
