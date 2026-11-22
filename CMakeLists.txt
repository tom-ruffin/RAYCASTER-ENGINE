cmake_minimum_required(VERSION 3.25)
project(RAYCASTER_ENGINE)

set(CMAKE_CXX_STANDARD 17)


add_executable(RAYCASTER_ENGINE main.cpp)

target_link_libraries(RAYCASTER_ENGINE
        PRIVATE
        freeglut
        opengl32
        glu32
)