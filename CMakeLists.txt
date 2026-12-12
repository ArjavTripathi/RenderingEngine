cmake_minimum_required(VERSION 3.16)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Threads REQUIRED)
find_package(OpenImageDenoise REQUIRED)

file(GLOB SOURCES CONFIGURE_DEPENDS Utility/*.cpp Vectors/*.cpp WorldObjects/*.cpp)
add_executable(raytracer main.cpp ${SOURCES})

target_include_directories(raytracer PRIVATE Utility Vectors WorldObjects)
target_compile_options(raytracer PRIVATE -Wall -Wextra)
target_link_libraries(raytracer PRIVATE Threads::Threads OpenImageDenoise)
