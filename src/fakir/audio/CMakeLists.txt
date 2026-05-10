set(SOURCES
    audio_backend_miniaudio.cpp
    audio_operator_graph.cpp
    operators/amplitude_operator.cpp
    audio_engine.cpp
)

add_library(fakir_audio STATIC ${SOURCES})

target_include_directories(fakir_audio PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/external/miniaudio
)
