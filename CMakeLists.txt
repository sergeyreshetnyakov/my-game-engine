cmake_minimum_required(VERSION 3.28)
project(my-game-engine C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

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

FetchContent_Declare(
  box3d
  GIT_REPOSITORY https://github.com/erincatto/box3d.git
  GIT_TAG v0.1.0
)
FetchContent_MakeAvailable(box3d)

file(COPY ${CMAKE_SOURCE_DIR}/textures DESTINATION ${CMAKE_BINARY_DIR}/)

add_executable(app "src/main.cpp"
  "src/core/sokol_impl.cpp"
  "src/core/stb_impl.cpp"

  "src/core/events/sokol_events_adapter.cpp"

  "src/core/physics/helpers.cpp"

  "src/core/renderer/meshes/primitives.cpp"
  "src/core/renderer/renderer.cpp"
  "src/core/renderer/resources/material.cpp"
  "src/core/renderer/resources/mesh.cpp"
  "src/core/renderer/resources/texture.cpp"

  "src/core/scene/node_index.cpp"
  "src/core/scene/nodes/node.cpp"
  "src/core/scene/nodes/node3d/node3d.cpp"
  "src/core/scene/nodes/node3d/camera/camera.cpp"
  "src/core/scene/nodes/node3d/transform/transform.cpp"

  "src/features/player_controller.cpp"
)
target_compile_definitions(app PRIVATE SOKOL_GLCORE)
target_compile_definitions(app PRIVATE SOKOL_DEBUG)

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
    box3d::box3d
)
