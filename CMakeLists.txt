cmake_minimum_required(VERSION 3.13)
project(TestProj LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

# SDL
set(SDL2_DIR "${CMAKE_SOURCE_DIR}/external/SDL2/SDL2-2.32.10/cmake")
find_package(SDL2 CONFIG REQUIRED)

# Imgui
set(IMGUI_PATH "${CMAKE_SOURCE_DIR}/external/imgui-1.92.5")

set(IMGUI_SOURCES
    ${IMGUI_PATH}/imgui.cpp
    ${IMGUI_PATH}/imgui_demo.cpp
    ${IMGUI_PATH}/imgui_draw.cpp
    ${IMGUI_PATH}/imgui_tables.cpp
    ${IMGUI_PATH}/imgui_widgets.cpp
    ${IMGUI_PATH}/backends/imgui_impl_sdl2.cpp
    ${IMGUI_PATH}/backends/imgui_impl_sdlrenderer2.cpp
)

# Create ImGui library FIRST
add_library(ImGui STATIC ${IMGUI_SOURCES})
target_include_directories(ImGui PUBLIC 
    ${IMGUI_PATH}
    ${IMGUI_PATH}/backends
)
target_link_libraries(ImGui PUBLIC SDL2::SDL2)

# Create executable (don't include IMGUI_SOURCES again since we're linking the library)
add_executable(TestProj src/main.cpp)

# Set include directories and link libraries for executable
target_link_libraries(TestProj PRIVATE 
    SDL2::SDL2 
    SDL2::SDL2main
    ImGui
)

# Copy SDL2.dll automatically
add_custom_command(
    TARGET TestProj POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:SDL2::SDL2>"
        $<TARGET_FILE_DIR:TestProj>
)