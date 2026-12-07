cmake_minimum_required(VERSION 3.16)
project(invasores)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

option(CON_SANITIZERS "Compilar con AddressSanitizer y UBSan" OFF)
option(CON_TSAN "Compilar con ThreadSanitizer" OFF)

if(CON_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -g)
    add_link_options(-fsanitize=address,undefined)
endif()

if(CON_TSAN)
    add_compile_options(-fsanitize=thread -g)
    add_link_options(-fsanitize=thread)
endif()

find_package(Threads REQUIRED)

enable_testing()
find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(invasores src/main.cpp)
target_link_libraries(invasores Threads::Threads)

add_executable(simulacion src/simulacion.cpp)
target_link_libraries(simulacion Threads::Threads)

add_executable(pruebas
    tests/test_vector2d.cpp
    tests/test_grilla.cpp
    tests/test_enemigos.cpp
    tests/test_nivel.cpp
    tests/test_arma_marcador.cpp
    tests/test_cola.cpp
    tests/test_juego.cpp
)
target_link_libraries(pruebas GTest::gtest GTest::gtest_main Threads::Threads)
gtest_discover_tests(pruebas)
