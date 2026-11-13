#root/CMakeLists.txt

cmake_minimum_required(VERSION 3.17)


project(imperfecta VERSION 1.0.0 LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)




FetchContent_Declare(
GLM
GIT_REPOSITORY https://github.com/g-truc/glm.git
GIT_TAG 1.0.3

)

FetchContent_MakeAvailable(GLM)

file(GLOB_RECURSE PROJECT_SOURCES
    "src/*.cpp" 
    "src/*.c" 
    "src/*.h" 
    "src/*.hpp"
    "include/*.h"
)



add_library(imperfecta_core STATIC

${PROJECT_SOURCES}

)






add_library(imperfecta::imperfecta ALIAS imperfecta_core)



target_include_directories(imperfecta_core   PUBLIC

${CMAKE_CURRENT_SOURCE_DIR}/include

)



target_link_libraries(imperfecta_core  PUBLIC
glm::glm
)





option(IMPERFECTA_BUILD_DEMOS  "Build physics demos" ON)
option(IMPERFECTA_BUILD_TESTS "Build Tests" ON)

if(IMPERFECTA_BUILD_DEMOS)
    add_subdirectory(demos)
endif()

if(IMPERFECTA_BUILD_TESTS)
enable_testing()
add_subdirectory(tests)
endif()