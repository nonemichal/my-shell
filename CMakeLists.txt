cmake_minimum_required(VERSION 3.15)

project(my-shell C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic)

option(BUILD_TESTS "Build Unit Tests" ON)

add_library(string_view string_view/src/string_view.c)
target_include_directories(string_view PUBLIC string_view/src)

add_executable(my-shell main.c)
target_link_libraries(my-shell PRIVATE string_view)

if(BUILD_TESTS)
    enable_testing()

    add_executable(string_view_tests string_view/tests/string_view_tests.c)
    target_include_directories(string_view_tests PRIVATE thirdparty/minunit)
    target_link_libraries(string_view_tests PRIVATE string_view)

    if(UNIX AND NOT APPLE)
        target_link_libraries(string_view_tests PRIVATE m rt)
    endif()

    add_test(NAME string_view COMMAND string_view_tests)
endif()
