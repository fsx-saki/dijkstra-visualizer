cmake_minimum_required(VERSION 3.10)
project(DijkstraVisualizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找SFML库
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# 设置编译器选项
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")
endif()

# 包含目录
include_directories(src)

# 创建assets目录
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/assets)

# 可执行文件
add_executable(DijkstraVisualizer
    src/main.cpp
    src/DijkstraVisualizer.cpp
    src/Graph.cpp
)

# 链接SFML库
target_link_libraries(DijkstraVisualizer sfml-graphics sfml-window sfml-system)

# 设置输出目录
set_target_properties(DijkstraVisualizer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin
)

# 安装目标
install(TARGETS DijkstraVisualizer DESTINATION bin)
