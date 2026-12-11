cmake_minimum_required(VERSION 3.20)
project(MiniRenderer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
if(UNIX AND NOT APPLE)
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
endif()
add_subdirectory(external/glfw)

add_library(glad STATIC external/glad/src/gl.c)
target_include_directories(glad PUBLIC external/glad/include)

add_executable(mini_renderer src/main.cpp)
target_include_directories(mini_renderer PRIVATE src external/glm)
target_compile_definitions(mini_renderer PRIVATE GLFW_INCLUDE_NONE)
target_link_libraries(mini_renderer PRIVATE glfw glad ${CMAKE_DL_LIBS})

if(MSVC)
    target_compile_options(mini_renderer PRIVATE /W4 /utf-8)
else()
    target_compile_options(mini_renderer PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(mini_renderer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

add_executable(math_check src/math_check.cpp)
target_include_directories(math_check PRIVATE external/glm)
set_target_properties(math_check PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)