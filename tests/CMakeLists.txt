add_executable(test_dyn test_dyn_array.c)
target_include_directories(test_dyn PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(test_dyn PRIVATE src)