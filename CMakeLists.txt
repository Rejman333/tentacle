cmake_minimum_required(VERSION 3.31)
project(TentacleDemo)

set(CMAKE_C_STANDARD 11)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_BRANCH master
)
FetchContent_MakeAvailable(raylib)


add_executable(${PROJECT_NAME} main.c
        joints/joint.c
        joints/joint.h
        helpers/draw_helpers.c
        helpers/draw_helpers.h)

target_link_libraries(TentacleDemo raylib)
