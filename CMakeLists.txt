cmake_minimum_required(VERSION 3.16)

project(smart_ptrs)

add_library(smart_ptrs INTERFACE)

target_include_directories(smart_ptrs INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
