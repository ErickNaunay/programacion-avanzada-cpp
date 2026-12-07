cmake_minimum_required(VERSION 3.16)
project(Invasores LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CON_SANITIZERS "Usar AddressSanitizer y UndefinedBehaviorSanitizer" OFF)
option(CON_TSAN "Usar ThreadSanitizer" OFF)

if(CON_SANITIZERS AND CON_TSAN)
    message(FATAL_ERROR "Elige solamente un tipo de sanitizer")
endif()

find_package(Threads REQUIRED)

add_executable(invasores src/main.cpp)
add_executable(simulacion src/simulacion.cpp)

foreach(objetivo invasores simulacion)
    target_compile_options(${objetivo} PRIVATE -Wall -Wextra)
    target_link_libraries(${objetivo} PRIVATE Threads::Threads)
endforeach()

# GoogleTest: usar el que ya exista o descargarlo con CMake.
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(pruebas tests/pruebas.cpp)
target_compile_options(pruebas PRIVATE -Wall -Wextra)
target_link_libraries(pruebas PRIVATE GTest::gtest_main Threads::Threads)

if(CON_SANITIZERS)
    foreach(objetivo invasores simulacion pruebas)
        target_compile_options(${objetivo} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(${objetivo} PRIVATE -fsanitize=address,undefined)
    endforeach()
endif()

if(CON_TSAN)
    foreach(objetivo invasores simulacion pruebas)
        target_compile_options(${objetivo} PRIVATE -fsanitize=thread -fno-omit-frame-pointer)
        target_link_options(${objetivo} PRIVATE -fsanitize=thread)
    endforeach()
endif()

enable_testing()
include(GoogleTest)
gtest_discover_tests(pruebas)
