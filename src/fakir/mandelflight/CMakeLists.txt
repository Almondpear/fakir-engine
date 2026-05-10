cmake_minimum_required(VERSION 3.16)

# Library für das MandelFlight‑Modul
add_library(fakir_mandelflight
    flight_engine.cpp
    flight_state.cpp
    flight_camera.cpp
    flight_layer.cpp
    flight_config.cpp
    flight_math.cpp
    flight_renderer.cpp
)

target_include_directories(fakir_mandelflight PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${GLFW_INCLUDE_DIR}
)

target_compile_features(fakir_mandelflight PUBLIC cxx_std_20)

find_package(OpenMP REQUIRED)
target_link_libraries(fakir_mandelflight PRIVATE
                        OpenMP::OpenMP_CXX
                        ${GLEW_LIB}
                        )
