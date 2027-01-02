cmake_minimum_required(VERSION 3.24)

project(dejavu LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Download FFmpeg
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

set(FFMPEG_DIR "${CMAKE_SOURCE_DIR}/external/ffmpeg")
set(FFMPEG_EXE "${FFMPEG_DIR}/bin/ffmpeg.exe")

if(NOT EXISTS "${FFMPEG_EXE}")

    message(STATUS "Downloading FFmpeg...")

    FetchContent_Declare(
        ffmpeg
        URL "https://github.com/FFmpeg-Builds/FFmpeg-Builds/releases/download/latest/ffmpeg-master-latest-win64-gpl.zip"
        SOURCE_DIR "${FFMPEG_DIR}"
        DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    )

    FetchContent_MakeAvailable(ffmpeg)

endif()

if(NOT EXISTS "${FFMPEG_EXE}")
    message(FATAL_ERROR "FFmpeg executable not found")
endif()
message(STATUS "FFmpeg found at ${FFMPEG_EXE}")

# Set up Dear ImGui

set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp 
    ${IMGUI_DIR}/imgui_widgets.cpp 
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp 
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
)

target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(imgui PUBLIC d3d11)

add_executable(dejavu 
    src/main.cpp 
    src/ui/ui.cpp
    src/platform/gui.cpp
    src/platform/paths.cpp
    src/audio/audio.cpp
    src/audio/player.cpp
)
target_include_directories(dejavu PRIVATE 
    src
    "${CMAKE_SOURCE_DIR}/external/portable-file-dialogs"
    "${CMAKE_SOURCE_DIR}/external/icon-font"
    "${CMAKE_SOURCE_DIR}/external/miniaudio"
)
target_link_libraries(dejavu PRIVATE imgui)

add_custom_command(
    TARGET dejavu POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FFMPEG_DIR}/bin/ffmpeg.exe"
        "$<TARGET_FILE_DIR:dejavu>/ffmpeg.exe"

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FFMPEG_DIR}/bin/ffprobe.exe"
        "$<TARGET_FILE_DIR:dejavu>/ffprobe.exe"
    
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FFMPEG_DIR}/bin/ffplay.exe"
        "$<TARGET_FILE_DIR:dejavu>/ffplay.exe"

    COMMENT "Copying FFmpeg executables"
    VERBATIM
)

# Copy application assets
add_custom_command(
    TARGET dejavu POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:dejavu>/assets"

    COMMENT "Copying application assets"
    VERBATIM
)