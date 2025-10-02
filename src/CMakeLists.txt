file(GLOB SRC_FILES *.c)

add_library(src ${SRC_FILES})

target_include_directories(src PUBLIC ${CMAKE_SOURCE_DIR}/include)

source_group(
    TREE "${PROJECT_SOURCE_DIR}/include"
    PREFIX "Header Files"
    FILES ${CMAKE_SOURCE_DIR}/include/*.h
)