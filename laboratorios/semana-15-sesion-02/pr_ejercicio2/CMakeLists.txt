cmake_minimum_required(VERSION 3.20)
project(cocina_cafeteria CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

option(CON_SANITIZERS "Compilar con AddressSanitizer y UBSan" OFF)
if(CON_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

option(CON_TSAN "Compilar con ThreadSanitizer" OFF)
if(CON_TSAN)
    add_compile_options(-fsanitize=thread)
    add_link_options(-fsanitize=thread)
endif()

find_package(GTest REQUIRED)
enable_testing()

add_executable(pruebas test_cocina.cpp)
target_link_libraries(pruebas GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(pruebas)
