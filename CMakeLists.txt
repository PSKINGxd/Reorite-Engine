# FFmpeg - Splash Screen Only
set(FFMPEG_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/FFmpeg")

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