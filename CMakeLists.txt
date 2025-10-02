cmake_minimum_required(VERSION 3.10.0)
project(dyn_array VERSION 0.1.0 LANGUAGES C)

include_directories(include)

add_subdirectory(src)
add_subdirectory(tests)

include(CTest)
enable_testing()

add_test(NAME DYNARRAYTEST COMMAND test_dyn)