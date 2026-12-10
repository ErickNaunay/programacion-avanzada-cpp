cmake_minimum_required(VERSION 3.16)

project(Invasores LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CON_SANITIZERS "Activar AddressSanitizer y UBSan" OFF)
option(CON_TSAN "Activar ThreadSanitizer" OFF)

if(CON_SANITIZERS AND CON_TSAN)
    message(FATAL_ERROR "No se pueden activar ambos sanitizers a la vez")
endif()

enable_testing()

find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

function(configurar_objetivo objetivo)
    target_include_directories(${objetivo} PRIVATE src)

    target_compile_options(${objetivo} PRIVATE
        -Wall
        -Wextra
    )

    target_link_libraries(${objetivo} PRIVATE Threads::Threads)

    if(CON_SANITIZERS)
        target_compile_options(${objetivo} PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )

        target_link_options(${objetivo} PRIVATE
            -fsanitize=address,undefined
        )
    endif()

    if(CON_TSAN)
        target_compile_options(${objetivo} PRIVATE
            -fsanitize=thread
            -fno-omit-frame-pointer
        )

        target_link_options(${objetivo} PRIVATE
            -fsanitize=thread
        )
    endif()
endfunction()

add_executable(invasores
    src/main.cpp
)

configurar_objetivo(invasores)

add_executable(simulacion
    src/simulacion.cpp
)

configurar_objetivo(simulacion)

add_executable(pruebas
    tests/pruebas.cpp
)

configurar_objetivo(pruebas)

target_link_libraries(pruebas PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(pruebas)
