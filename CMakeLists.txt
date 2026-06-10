cmake_minimum_required(VERSION 3.16)

project(cpp_http_server VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cpp-http-server
    src/main.cpp
)

if (MSVC)
    target_compile_options(cpp-http-server PRIVATE /W4)
else()
    target_compile_options(cpp-http-server PRIVATE -Wall -Wextra -Wpedantic)
endif()
