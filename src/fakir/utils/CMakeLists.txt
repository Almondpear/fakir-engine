cmake_minimum_required(VERSION 3.16)

# Library für allgemeine Hilfsfunktionen
add_library(fakir_utils
    utils.cpp
)

target_include_directories(fakir_utils PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_compile_features(fakir_utils PUBLIC cxx_std_20)
