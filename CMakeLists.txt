cmake_minimum_required(VERSION 3.12.0)
project (window_tut VERSION 1.0.0 )
set (CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)

add_executable(window_tut 
src/config.cpp
src/main.cpp 
src/LinearAlgebra.cpp
src/glad.c
src/factories/factory.cpp
src/factories/mesh_factory.cpp  
src/factories/texture_factory.cpp  
src/systems/camera_system.cpp
src/systems/motion_system.cpp
src/systems/render_system.cpp
src/systems/animation_system.cpp
src/view/shader.cpp
src/controller/app.cpp)

target_include_directories(window_tut PRIVATE dependencies)

# Absolute project root, so asset paths don't depend on the working directory
target_compile_definitions(window_tut PRIVATE PROJECT_ROOT="${CMAKE_SOURCE_DIR}")

#find_package(glfw3 3.3 REQUIRED)

#target_link_libraries(window_tut glfw)
##find_package(glfw3 3.3 REQUIRED)

target_link_directories(window_tut PRIVATE ${CMAKE_SOURCE_DIR})

target_link_libraries(window_tut PRIVATE glfw3 OpenGL::GL)