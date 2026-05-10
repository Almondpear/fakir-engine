add_library(fakir_engine INTERFACE)

add_subdirectory(core)
add_subdirectory(audio)
add_subdirectory(mandelflight)
add_subdirectory(utils)

target_link_libraries(fakir_engine INTERFACE
    fakir_core
    fakir_audio
    fakir_mandelflight
    fakir_utils
)

target_include_directories(fakir_engine INTERFACE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external
)
