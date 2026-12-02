cmake_minimum_required(VERSION 3.16)
project(func LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(func INTERFACE)
target_include_directories(func INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(func INTERFACE cxx_std_17)

if(MSVC)
  target_compile_options(func INTERFACE /W4 /permissive-)
else()
  target_compile_options(func INTERFACE -Wall -Wextra -Wpedantic)
endif()
