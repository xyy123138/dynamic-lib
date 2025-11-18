cmake_minimum_required(VERSION 3.10)
project(DynamicLoadLibDemo)

add_compile_options(-w -Os -fPIC)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# 插件接口头文件
include_directories(${CMAKE_SOURCE_DIR})

# 编译插件为动态库
add_library(sample_plugin SHARED sample_plugin.cpp)
set_target_properties(sample_plugin PROPERTIES OUTPUT_NAME "sample_plugin")
# 生成 libsample_plugin.so

# 编译主程序
add_executable(main main.cpp plugin_loader.cpp)
target_link_libraries(main dl)

# 如果有其他插件，按类似方式添加