cmake_minimum_required(VERSION 3.20)
project(PathTracingInAHeadset CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

# Poses, images and the exchange between threads. No external dependencies.
add_library(core
    src/core/geometry.cpp
    src/core/image.cpp
    src/core/motion_detector.cpp)
target_include_directories(core PUBLIC src)
target_link_libraries(core PUBLIC Threads::Threads)

enable_testing()
foreach(name pose motion_detector field_of_view stereo_frame latest)
    add_executable(${name}_test tests/${name}_test.cpp)
    target_link_libraries(${name}_test PRIVATE core)
    add_test(NAME ${name} COMMAND ${name}_test)
endforeach()

# The application needs Windows and SDKs that are not distributed here.
option(BUILD_APP "Build the application (Windows, Maxwell 3.1 and Oculus 0.5 SDKs)" OFF)
if(BUILD_APP)
    set(SDK_INCLUDE_DIRS "" CACHE STRING "Include folders of Maxwell, LibOVR, GLEW and GLUT")
    set(SDK_LIBRARIES "" CACHE STRING "Libraries of Maxwell, LibOVR, GLEW and GLUT")
    add_executable(viewer
        src/app/main.cpp
        src/app/application.cpp
        src/headset/eye_textures.cpp
        src/headset/headset.cpp
        src/rendering/maxwell_session.cpp
        src/rendering/render_thread.cpp
        src/rendering/scene_renderer.cpp)
    target_compile_definitions(viewer PRIVATE NOMINMAX)
    target_include_directories(viewer SYSTEM PRIVATE ${SDK_INCLUDE_DIRS})
    target_link_libraries(viewer PRIVATE core ${SDK_LIBRARIES} opengl32)
endif()
