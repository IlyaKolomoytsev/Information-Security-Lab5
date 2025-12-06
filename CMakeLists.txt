cmake_minimum_required(VERSION 4.0)
project(lab5)

set(CMAKE_CXX_STANDARD 20)
find_package(OpenSSL REQUIRED)

add_executable(lab5 main.cpp)
target_link_libraries(lab5 OpenSSL::Crypto OpenSSL::SSL)
