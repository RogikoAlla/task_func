cmake_minimum_required(VERSION 3.16)
project(func LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(func src/factory.cpp)
target_include_directories(func PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(func PUBLIC cxx_std_17)

if(MSVC)
  target_compile_options(func PUBLIC /W4 /permissive- /utf-8)
else()
  target_compile_options(func PUBLIC -Wall -Wextra -Wpedantic
                                     -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(func_tests
  tests/smoke_test.cpp
  tests/function_test.cpp
  tests/factory_test.cpp
  tests/ident_test.cpp
  tests/constant_test.cpp
  tests/power_test.cpp
  tests/exponential_test.cpp
  tests/polynomial_test.cpp
  tests/example_test.cpp
  tests/add_test.cpp
  tests/sub_test.cpp
  tests/mul_test.cpp
  tests/div_test.cpp
  tests/nested_test.cpp
  tests/arithmetic_error_test.cpp
  tests/error_message_test.cpp
  tests/root_test.cpp
  tests/plot_test.cpp
)
target_link_libraries(func_tests PRIVATE func GTest::gmock_main)
include(GoogleTest)
gtest_discover_tests(func_tests)
