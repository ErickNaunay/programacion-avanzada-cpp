cmake_minimum_required(VERSION 3.20)
project(Invasores LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CON_SANITIZERS "Compilar con AddressSanitizer y UBSan" OFF)
if(CON_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

option(CON_TSAN "Compilar con ThreadSanitizer" OFF)
if(CON_TSAN)
    add_compile_options(-fsanitize=thread -fno-omit-frame-pointer)
    add_link_options(-fsanitize=thread)
endif()

find_package(Threads REQUIRED)
find_package(GTest REQUIRED)

add_executable(invasores src/main.cpp)
target_include_directories(invasores PRIVATE src)
target_compile_options(invasores PRIVATE -Wall -Wextra)
target_link_libraries(invasores PRIVATE Threads::Threads)

add_executable(simulacion src/simulacion.cpp)
target_include_directories(simulacion PRIVATE src)
target_compile_options(simulacion PRIVATE -Wall -Wextra)
target_link_libraries(simulacion PRIVATE Threads::Threads)

add_executable(pruebas tests/test_invasores.cpp)
target_include_directories(pruebas PRIVATE src)
target_compile_options(pruebas PRIVATE -Wall -Wextra)
target_link_libraries(pruebas PRIVATE GTest::gtest_main Threads::Threads)

enable_testing()
include(GoogleTest)
gtest_discover_tests(pruebas DISCOVERY_MODE PRE_TEST)