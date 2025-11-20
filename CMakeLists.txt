cmake_minimum_required(VERSION 3.15)
project(PocoDemo LANGUAGES CXX)

# ----------------------------------------
# Opções de build para debug
# ----------------------------------------
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Poco REQUIRED Foundation Util)

add_executable(poco_demo main.cpp)

target_link_libraries(poco_demo PRIVATE Poco::Foundation Poco::Util)

set_target_properties(poco_demo PROPERTIES RUNTIME_OUTPUT_DIRECTORY
                                           ${CMAKE_BINARY_DIR}/bin)
