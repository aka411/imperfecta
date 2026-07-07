#demo/CMakeLists.txt
cmake_minimum_required(VERSION 3.14)


project(demo VERSION 1.0.0 LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
GLM
GIT_REPOSITORY https://github.com/g-truc/glm.git
GIT_TAG 1.0.3

)


FetchContent_MakeAvailable(GLM)



FetchContent_Declare(
RayLib
GIT_REPOSITORY https://github.com/raysan5/raylib.git
GIT_TAG 5.5

)

FetchContent_MakeAvailable(RayLib)



add_subdirectory(    
    ${CMAKE_CURRENT_SOURCE_DIR}/../ 
    ${CMAKE_BINARY_DIR}/imperfecta-build
)



add_executable(demo 
"main.cpp"
)



target_link_libraries(demo PRIVATE
imperfecta::imperfecta
raylib
glm::glm
)
