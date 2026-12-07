cmake_minimum_required(VERSION 3.16)

project(Invasores LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra)

option(CON_SANITIZERS "Activar ASan y UBSan" OFF)
option(CON_TSAN "Activar ThreadSanitizer" OFF)

if(CON_SANITIZERS AND CON_TSAN)
    message(FATAL_ERROR
        "No se pueden combinar ASan y TSan")
endif()

if(CON_SANITIZERS)
    add_compile_options(
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )

    add_link_options(
        -fsanitize=address,undefined
    )
endif()

if(CON_TSAN)
    add_compile_options(
        -fsanitize=thread
        -fno-omit-frame-pointer
    )

    add_link_options(
        -fsanitize=thread
    )
endif()

find_package(GTest REQUIRED)

enable_testing()

add_executable(pruebas
    tests/test_hito.cpp
)

target_include_directories(pruebas PRIVATE src)

target_link_libraries(pruebas PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(pruebas)