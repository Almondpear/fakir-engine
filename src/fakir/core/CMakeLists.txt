add_library(fakir_core
    engine.cpp
    engine_state.cpp
)

target_include_directories(fakir_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)
