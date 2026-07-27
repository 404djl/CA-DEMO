cmake_minimum_required(VERSION 3.10)

project(ta_loader)

add_executable(ta_loader loader.cpp)

target_include_directories(ta_loader PRIVATE include)

set(QSEECOMAPI_LIB ${CMAKE_CURRENT_SOURCE_DIR}/libs/arm64-v8a/libQSEEComAPI.so)

target_link_libraries(
    ta_loader
    ${QSEECOMAPI_LIB}
)
