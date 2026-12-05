cmake_minimum_required(VERSION 3.28)
project(my-game-engine CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Werror -fsanitize=undefined -fsanitize=address")

add_executable(app "src/main.cpp"
    "src/core/sokol_impl.cpp"
    "src/core/stb_impl.cpp"
    "src/core/renderer/renderer.cpp"
    "src/core/renderer/resources/mesh.cpp"
    "src/core/renderer/resources/texture.cpp"
    "src/core/renderer/resources/material.cpp"
    "src/core/renderer/meshes/primitives.cpp"
    "src/core/scene/node.cpp"
    "src/core/scene/node3d/node3d.cpp"
    "src/core/scene/node3d/camera/camera.cpp"
    "src/core/scene/node3d/transform/transform.cpp"
    "src/core/events/sokol_events_adapter.cpp"
    "src/features/player_controller.cpp"
)

# target_link_options(app BEFORE PUBLIC -fsanitize=undefined PUBLIC -fsanitize=address)
target_compile_definitions(app PRIVATE SOKOL_GLCORE)
target_compile_definitions(app PRIVATE SOKOL_DEBUG)

include(FetchContent)

FetchContent_Declare(
    sokol
    GIT_REPOSITORY https://github.com/floooh/sokol.git
    GIT_TAG master
)
FetchContent_MakeAvailable(sokol)

FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb
    GIT_TAG master
)
FetchContent_MakeAvailable(stb)

FetchContent_Declare(
    HandmadeMath
    GIT_REPOSITORY https://github.com/HandmadeMath/HandmadeMath.git
    GIT_TAG master
)
FetchContent_MakeAvailable(HandmadeMath)

file(COPY ${CMAKE_SOURCE_DIR}/textures DESTINATION ${CMAKE_BINARY_DIR}/)

target_include_directories(app PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${sokol_SOURCE_DIR}
    ${stb_SOURCE_DIR}
    ${handmademath_SOURCE_DIR}
)

find_package(OpenGL REQUIRED)
target_link_libraries(app PRIVATE
    m
    kernel32
    user32
    shell32
    gdi32
    opengl32
    OpenGL::GL
)
