cmake_minimum_required(VERSION 3.13)
project(TestProj LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

# SDL
set(SDL2_DIR "${CMAKE_SOURCE_DIR}/external/SDL2/SDL2-2.32.10/cmake")
find_package(SDL2 CONFIG REQUIRED)

add_executable(TestProj src/main.cpp)

target_link_libraries(TestProj PRIVATE SDL2::SDL2 SDL2::SDL2main)

# Copy SDL2.dll automatically
add_custom_command(
    TARGET TestProj POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:SDL2::SDL2>"
        $<TARGET_FILE_DIR:TestProj>
)
