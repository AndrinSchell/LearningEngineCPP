# Main application
add_executable(TestProj main.cpp)
target_link_libraries(TestProj PRIVATE TestProjLib)

# Copy SDL2.dll automatically
add_custom_command(
    TARGET TestProj POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:SDL2::SDL2>"
        $<TARGET_FILE_DIR:TestProj>
)

# Add other executables simmilarly