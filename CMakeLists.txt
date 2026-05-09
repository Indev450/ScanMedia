cmake_minimum_required(VERSION 3.10)

project(scanmedia)

file(GLOB ROOT_SRC src/*.cpp)

add_executable(scanmedia
    ${ROOT_SRC}
)

target_compile_features(scanmedia PUBLIC cxx_std_17)
