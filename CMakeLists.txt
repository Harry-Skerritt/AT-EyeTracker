cmake_minimum_required(VERSION 3.31)
project(AT_EyeTracker)

set(CMAKE_CXX_STANDARD 20)

# SDL
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

add_subdirectory(third_party/SDL)

# SDL Image
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED OFF)
add_subdirectory(third_party/SDL_Image)

# DearImGUI
file (GLOB IMGUI_SOURCES
        third_party/imgui/imgui.cpp
        third_party/imgui/imgui_draw.cpp
        third_party/imgui/imgui_tables.cpp
        third_party/imgui/imgui_widgets.cpp
        third_party/imgui/backends/imgui_impl_sdl3.cpp
        third_party/imgui/backends/imgui_impl_opengl3.cpp
)


add_library(imgui STATIC ${IMGUI_SOURCES})

target_include_directories(imgui PUBLIC
        third_party/imgui
        third_party/imgui/backends
)

target_link_libraries(imgui PUBLIC SDL3::SDL3-static)

# Setup Exec
set(SOURCES
        src/main.cpp
        src/Window/Window.h
        src/Window/Window.cpp
        src/MainWindow/MainWindow.h
        src/MainWindow/MainWindow.cpp
        src/MainWindow/DynamicTriggers.h
        src/MainWindow/DynamicTriggers.cpp
        src/OverlayWindow/OverlayWindow.h
        src/OverlayWindow/OverlayWindow.cpp
        src/EyeTracker/EyeTracker.h
        src/EyeTracker/EyeTracker.cpp
        src/CustomTrackingListener/CustomTrackingListener.h
        src/CustomTrackingListener/CustomTrackingListener.cpp
        src/FileIO/FileIO.h
        src/FileIO/FileIO.cpp
        src/MenuBar/MenuBar.h
        src/MenuBar/MenuBar.cpp
)

if (WIN32)
    list(APPEND SOURCES src/VirtualKeyboard/VirtualKeyboard_win.cpp)
    list(APPEND SOURCES src/OverlayWindow/OverlayWindow_win.cpp)
elseif (APPLE)
    list(APPEND SOURCES src/VirtualKeyboard/VirtualKeyboard_mac.cpp)
    list(APPEND SOURCES src/OverlayWindow/OverlayWindow_mac.mm)
    list(APPEND SOURCES src/MacHelpers/MacHelpers.mm)
    find_library(CORE_GRAPHICS CoreGraphics)
endif ()

add_executable(${PROJECT_NAME} ${SOURCES})

# Beam Eye Tracking SDK
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/beam_eye_tracker_sdk-2.2.0/include
)

if (APPLE)
    target_link_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/beam_eye_tracker_sdk-2.2.0/lib/macos
    )
elseif (WIN32)
    target_link_directories(${PROJECT_NAME} PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/third_party/beam_eye_tracker_sdk-2.2.0/lib/win64
    )
elseif (UNIX)
    target_link_directories(${PROJECT_NAME} PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/third_party/beam_eye_tracker_sdk-2.2.0/lib/linux64
    )
endif ()

# Add Libs
target_link_libraries(${PROJECT_NAME} PRIVATE
        beam_eye_tracker_client
        SDL3::SDL3-static
        SDL3_image::SDL3_image
        imgui
)

# Beam SDK Lib Linking
if (APPLE)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/third_party/beam_eye_tracker_sdk-2.2.0/lib/macos/libbeam_eye_tracker_client.dylib"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
elseif (WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/third_party/beam_eye_tracker_sdk-2.2.0/bin/win64/beam_eye_tracker_client.dll"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()

# OpenGL linking
if (WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE opengl32)
elseif (APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework OpenGL")
endif()


# Input Library Linking
if (APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${CORE_GRAPHICS})
endif ()

# Copy Assets Folder
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# Change Output Name
set_target_properties(AT_EyeTracker PROPERTIES
        OUTPUT_NAME "OcuKey"
)

if(DEBUG_MODE)
    target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG_MODE)
endif ()