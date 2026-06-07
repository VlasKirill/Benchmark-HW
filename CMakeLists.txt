cmake_minimum_required(VERSION 3.10)

project(Benchmark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(Benchmark_SRCS
    tests/testMain.cpp
    src/Timer.cpp
)

add_executable(Benchmark
    ${Benchmark_SRCS}
)

target_include_directories(Benchmark PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(WIN32)
    target_compile_definitions(Benchmark PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

set_target_properties(Benchmark PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/tests"
)