cmake_minimum_required(VERSION 3.31)
project(AT_EyeTracker)

set(CMAKE_CXX_STANDARD 20)

add_executable(${PROJECT_NAME} main.cpp)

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

target_link_libraries(${PROJECT_NAME} PRIVATE
    beam_eye_tracker_client
)
