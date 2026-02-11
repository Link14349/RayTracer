cmake_minimum_required(VERSION 3.10)
project(RayTracer)

set(CMAKE_CXX_STANDARD 17)
# 确保编译模式为 Debug
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# 如果是 Apple 芯片，建议显式指定（可选）
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

include_directories("./include/")

# 搜索路径优化 (针对 Apple Silicon)
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(RayTracer main.cpp src/window.cpp src/texture.cpp src/scene.cpp src/object.cpp src/stb_impl.cpp)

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