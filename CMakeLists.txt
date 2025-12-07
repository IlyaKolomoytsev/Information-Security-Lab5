cmake_minimum_required(VERSION 4.0)
project(lab5)

set(CMAKE_CXX_STANDARD 20)
find_package(OpenSSL REQUIRED)
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

add_executable(lab5 main.cpp
        md5.h
        md5.cpp)
target_link_libraries(lab5 OpenSSL::Crypto OpenSSL::SSL)
add_executable(comparison performance_comparison.cpp
        md5.h
        md5.cpp)
