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

# SDL2 Dependencies
find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)

# FFmpeg
set(FFMPEG_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/FFmpeg")

add_executable(ReoriteEngine main.cpp)

if(MINGW) 
    target_link_options(ReoriteEngine PRIVATE -mconsole)
endif()

target_include_directories(ReoriteEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    "${FFMPEG_ROOT}/include"
)

target_link_libraries(ReoriteEngine PRIVATE
    PkgConfig::SDL2
    PkgConfig::SDL2_IMAGE
    PkgConfig::SDL2_TTF

    "${FFMPEG_ROOT}/lib/libavformat.dll.a"
    "${FFMPEG_ROOT}/lib/libavcodec.dll.a"
    "${FFMPEG_ROOT}/lib/libswscale.dll.a"
    "${FFMPEG_ROOT}/lib/libswresample.dll.a"
    "${FFMPEG_ROOT}/lib/libavutil.dll.a"
)

# Copy FFmpeg Runtime DLLs
file(GLOB FFMPEG_RUNTIME_DLLS CONFIGURE_DEPENDS
    "${FFMPEG_ROOT}/bin/*.dll"
)

foreach(FFMPEG_DLL IN LISTS FFMPEG_RUNTIME_DLLS)
    add_custom_command(TARGET ReoriteEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FFMPEG_DLL}"
        "$<TARGET_FILE_DIR:ReoriteEngine>"
        VERBATIM
    )
endforeach()