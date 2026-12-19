cmake_minimum_required(VERSION 3.16)

project(tcp_socket VERSION 1.2.0 LANGUAGES CXX)

# C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 自动处理
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 指定 logger 版本
set(LOG_VERSION 1.0.0)
# 指定 logger 路径
set(LOG_DIR "/home/wud/code/thirdparty/log/${LOG_VERSION}")

# 查找 Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
    QuickControls2
    Widgets
)

# 查找 MySQL
find_package(PkgConfig REQUIRED)
pkg_check_modules(MYSQL REQUIRED IMPORTED_TARGET mysqlclient)

# 查找其他第三方库
find_package(spdlog REQUIRED)
find_package(nlohmann_json REQUIRED)

# 客户端源文件
set(SRC_CLIENT
    src/client/client.h
)

# 服务端源文件
set(SRC_SERVER
    src/server/epoll/io_epoll.h
)

# 创建静态库
add_library(tcp_socket STATIC
    ${SRC_CLIENT}
    ${SRC_SERVER}
    src/tcp.cc
)

# 头文件目录
target_include_directories(tcp_socket
    PUBLIC
    "${LOG_DIR}/include"
    ${PROJECT_SOURCE_DIR}/include
)

# 链接第三方库
target_link_libraries(tcp_socket
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Widgets
    PkgConfig::MYSQL
    nlohmann_json::nlohmann_json

    PUBLIC
    spdlog::spdlog
    "${LOG_DIR}/lib/liblogger.a"
)

# 输出项目信息
message(STATUS "项目名称：${PROJECT_NAME}")
message(STATUS "C++标准：${CMAKE_CXX_STANDARD}")
message(STATUS "项目根目录：${PROJECT_SOURCE_DIR}")
message(STATUS "VERSION: ${PROJECT_VERSION}")
message(STATUS "MAJOR: ${PROJECT_VERSION_MAJOR}")
message(STATUS "MINOR: ${PROJECT_VERSION_MINOR}")
message(STATUS "PATCH: ${PROJECT_VERSION_PATCH}")

add_subdirectory(example)
