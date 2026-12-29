cmake_minimum_required(VERSION 3.16)

project(adas_executor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 核心库：src 下的全部实现，对外暴露 include 和 src 两个头文件目录
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_library(training ${CORE_SOURCES})

target_include_directories(training PUBLIC
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/src"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(training PRIVATE -Wall -Wextra)
endif()

# 测试：只有在能找到 GTest 时才构建
find_package(GTest QUIET)

if(GTest_FOUND)
    enable_testing()

    add_executable(car_test tests/car_test.cpp)
    target_link_libraries(car_test PRIVATE
        training
        GTest::gtest
        GTest::gtest_main
    )

    add_test(NAME car_test COMMAND car_test)
else()
    message(STATUS "GTest not found, tests will be skipped")
endif()

# 交互演示程序（可选）
if(EXISTS "${CMAKE_SOURCE_DIR}/play.cpp")
    add_executable(play play.cpp)
    target_link_libraries(play PRIVATE training)
endif()
