cmake_minimum_required(VERSION 3.22)
project(mina-no-taiko LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/core/timer.cpp
    src/core/state_machine.cpp
    src/core/game_loop.cpp
    src/rendering/shader.cpp
    src/rendering/renderer.cpp
    src/rendering/text_renderer.cpp
    src/input/input_manager.cpp
    src/ui/button.cpp
    src/ui/carousel.cpp
    src/ui/menu_state.cpp
    src/scene/scene.cpp
    src/scene/elements/track.cpp
    src/scene/elements/note.cpp
    src/scene/elements/hit_zone.cpp
    src/game/gameplay_state.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL3::SDL3
    glad::glad
    glm::glm
    OpenGL::GL
)
