cmake_minimum_required(VERSION 3.27)
project(ProiectInceput)

set(CMAKE_CXX_STANDARD 20)

include_directories(/usr/local/include)
link_directories(/usr/local/lib)

add_executable(ProiectInceput main.cpp Camera.cpp Mesh.cpp Model3D.cpp Shader.cpp stb_image.cpp tiny_obj_loader.cpp Window.cpp SkyBox.cpp)

target_link_libraries(ProiectInceput glfw "-framework OpenGL")