cmake_minimum_required(VERSION 3.20)
project(bst C)

set(CMAKE_C_STANDARD 23)

file(GLOB SRC_FILES CONFIGURE_DEPENDS
        src/*.c
)

add_executable(bst ${SRC_FILES})

target_include_directories(bst PRIVATE include)

target_link_libraries(bst PRIVATE m)

target_compile_options(bst PRIVATE
        -Wall
        -Wextra
        -Werror
        -pedantic
        $<$<CONFIG:Debug>:-g3>
        $<$<CONFIG:Debug>:-O0>
)
