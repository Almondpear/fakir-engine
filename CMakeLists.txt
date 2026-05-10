cmake_minimum_required(VERSION 3.20)
project(fakir-engine LANGUAGES CXX)

if (MSVC)
    add_compile_options(/utf-8)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GLEW_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/external/glew/include CACHE PATH "" FORCE)
set(GLFW_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/external/glfw/include CACHE PATH "" FORCE)

set(GLEW_LIB ${CMAKE_SOURCE_DIR}/external/glew/lib/glew32.lib CACHE FILEPATH "" FORCE)
set(GLFW_LIB ${CMAKE_SOURCE_DIR}/external/glfw/lib/glfw3.lib CACHE FILEPATH "" FORCE)


include_directories(${CMAKE_SOURCE_DIR}/include)

add_subdirectory(src/fakir)
add_subdirectory(tests)
add_subdirectory(desktop_app)
