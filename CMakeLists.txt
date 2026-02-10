cmake_minimum_required(VERSION 3.10)
project(MacRayTracer)

set(CMAKE_CXX_STANDARD 17)

include_directories("./include/")

# 搜索路径优化 (针对 Apple Silicon)
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(RayTracer main.cpp src/window.cpp)

target_link_libraries(RayTracer 
    PRIVATE 
    GLEW::GLEW
    glfw 
    OpenGL::GL
    "-framework Cocoa"
    "-framework IOKit"
    "-framework CoreVideo"
)
target_link_libraries(RayTracer PRIVATE glm::glm)