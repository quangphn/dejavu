cmake_minimum_required(VERSION 3.20)

project(dejavu LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Download ffmpeg if necessary

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

if(IS_DIRECTORY ${CMAKE_SOURCE_DIR}/external/ffmpeg)
    message(STATUS "FFmpeg folder exists!")
else()
    message(STATUS "Folder does not exist, downloading now...")
    FetchContent_Declare(
        ffmpeg 
        URL "https://github.com/FFmpeg-Builds/FFmpeg-Builds/releases/download/latest/ffmpeg-master-latest-win64-gpl.zip"
        SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/ffmpeg"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(ffmpeg)
endif()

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
)
target_include_directories(dejavu PRIVATE src)
target_link_libraries(dejavu PRIVATE imgui)