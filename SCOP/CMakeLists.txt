cmake_minimum_required(VERSION 3.16)
project(scop C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Lets VS Code find your headers (removes the red squiggles)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------- GLFW ----------
# Use GLFW if it's installed; otherwise download and build it automatically
find_package(glfw3 3.3 QUIET)

if(NOT glfw3_FOUND)
    message(STATUS "GLFW not found on system, downloading it...")
    include(FetchContent)

    set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
    )
    FetchContent_MakeAvailable(glfw)
endif()

# ---------- OpenGL ----------
find_package(OpenGL REQUIRED)

# ---------- GLAD ----------
add_library(glad STATIC src/glad.c)
target_include_directories(glad PUBLIC include)
target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})   # needed on Linux

# ---------- Program ----------
add_executable(scop src/main.cpp)
target_link_libraries(scop PRIVATE glad glfw OpenGL::GL)

if(APPLE)
    # Hide macOS "OpenGL is deprecated" warnings
    target_compile_definitions(scop PRIVATE GL_SILENCE_DEPRECATION)
endif()
