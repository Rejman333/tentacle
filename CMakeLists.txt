cmake_minimum_required(VERSION 3.31)
project(TentacleDemo)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_BRANCH master
)
FetchContent_MakeAvailable(raylib)


add_executable(${PROJECT_NAME} main.cpp
                joints/jointQuat.cpp
                joints/jointQuat.h)

target_link_libraries(TentacleDemo raylib)
