cmake_minimum_required(VERSION 3.27)

project(Cina LANGUAGES CXX)

set(CINA_VERSION_MAJOR 0)
set(CINA_VERSION_MINOR 1)
set(CINA_VERSION_PATCH 0)

add_compile_definitions(CINA_VERSION_MAJOR=${CINA_VERSION_MAJOR})
add_compile_definitions(CINA_VERSION_MINOR=${CINA_VERSION_MINOR})
add_compile_definitions(CINA_VERSION_PATCH=${CINA_VERSION_PATCH})

set(CMAKE_CXX_STANDARD 26)

set(CINA_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_subdirectory(cina)