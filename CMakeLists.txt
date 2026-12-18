cmake_minimum_required(VERSION 3.31)
project(WhyReset CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_library(vectortable firmware/vector_table.cpp)
target_compile_features(vectortable PUBLIC cxx_std_20)

add_library(mylib firmware/mylib.cpp)
target_compile_features(mylib PUBLIC cxx_std_20)

#add_executable(whyreset src/main.cpp)
#target_link_libraries(whyreset PRIVATE mylib)   