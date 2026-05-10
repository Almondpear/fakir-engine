add_executable(fakir_desktop2 desktop_app2.cpp)

target_include_directories(fakir_desktop2 PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${GLFW_INCLUDE_DIR}
    ${GLEW_INCLUDE_DIR}
)

target_link_libraries(fakir_desktop2 PRIVATE
    ${GLFW_LIB}
    ${GLEW_LIB}
    opengl32
)

add_custom_command(TARGET fakir_desktop2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/external/glew/bin/glew32.dll
    $<TARGET_FILE_DIR:fakir_desktop2>
)
