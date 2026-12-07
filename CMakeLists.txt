cmake_minimum_required(VERSION 3.20)
project(oop_labs LANGUAGES CXX)

if(NOT WIN32 OR NOT MSVC)
    message(FATAL_ERROR "Use Windows and MSVC")
endif()

# Указываем компилятору, какие файлы нужно собрать в один exe
add_executable(oop_labs 
    src/main.cpp 
    src/labs.cpp
)

target_compile_features(oop_labs PRIVATE cxx_std_17)
target_compile_options(oop_labs PRIVATE /W4 /utf-8)