#demos/CMakeLists.txt
cmake_minimum_required(VERSION 3.14)


project(imperfecta_demo VERSION 1.0.0 LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)



FetchContent_Declare(
RayLib
GIT_REPOSITORY https://github.com/raysan5/raylib.git
GIT_TAG 5.5

)

FetchContent_MakeAvailable(RayLib)





add_executable(demo 
    "main.cpp"
)

target_include_directories(demo PRIVATE
${CMAKE_CURRENT_SOURCE_DIR}/common
)

target_link_libraries(demo PRIVATE
imperfecta::imperfecta
raylib
glm::glm
)
