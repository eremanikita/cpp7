cmake_minimum_required(VERSION 3.14)
project(FunctionLibrary)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/release-1.12.1.zip
)

enable_testing()

add_library(FunctionLibrary
    TFunction.cpp
        ident/IdentFunc.cpp
        const/ConstFunc.cpp
        power/PowerFunc.cpp
        exp/ExpFunc.cpp
        polynomian/PolynomialFunc.cpp
    FunctionFactory.cpp
    Operators.cpp
    GradientDescent.cpp
)

target_include_directories(FunctionLibrary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(FunctionTest FunctionTest.cpp)
target_link_libraries(FunctionTest FunctionLibrary GTest::gtest_main)

add_executable(main main.cpp)
target_link_libraries(main FunctionLibrary)

include(GoogleTest)
gtest_discover_tests(FunctionTest)
