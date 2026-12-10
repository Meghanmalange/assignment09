cmake_minimum_required(VERSION 3.17)
project(assignment06)



link_libraries(cs4722 glfw3 opengl32 glu32)

set(CMAKE_CXX_STANDARD 20)


# Platform-specific library directories and linking
if(APPLE)
    include_directories(${CMAKE_SOURCE_DIR}/cs4722lib/include)

    link_directories(  ${CMAKE_SOURCE_DIR}/cs4722lib/lib/macos)
    link_libraries(
            cs4722 glfw3
            "-framework OpenGL"
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo")
elseif(WIN32)
    include_directories(c:/cs4722lib/include ${CMAKE_SOURCE_DIR}/cs4722lib/include)
    link_directories(c:/cs4722lib ${CMAKE_SOURCE_DIR}/cs4722lib/lib/windows)
    link_libraries(
            cs4722 glfw3 opengl32)
else()
    # Linux
    #    target_link_directories( PRIVATE ${CMAKE_SOURCE_DIR}/cs4722lib/lib/linux)
    #    target_link_libraries(
    #            cs4722 glfw3 GL dl pthread X11)
endif()


add_executable(scene main.cpp)
configure_file(fragment_shader.glsl . )
configure_file(vertex_shader.glsl .)