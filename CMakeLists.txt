#[[
This File Can be Modified Every ALPHA BUILD
Release > 0.0.0 < Beta
            ^
          ALPHA

Right Now This Code was edited on 0.1.6
]]

cmake_minimum_required(VERSION 3.20)

project(ReoriteEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)

add_executable(ReoriteEngine main.cpp)

target_include_directories(ReoriteEngine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(ReoriteEngine PRIVATE PkgConfig::SDL2 PkgConfig::SDL2_IMAGE PkgConfig::SDL2_TTF)
