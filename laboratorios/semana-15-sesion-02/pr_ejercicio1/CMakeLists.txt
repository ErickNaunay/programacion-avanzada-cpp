cmake_minimum_required(VERSION 3.20)
project(inventario_cafeteria CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

option(CON_SANITIZERS "Compilar con AddressSanitizer y UBSan" OFF)
if(CON_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

find_package(GTest REQUIRED)
enable_testing()

add_executable(pruebas test_inventario.cpp)
target_link_libraries(pruebas GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(pruebas)
