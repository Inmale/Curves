cmake_minimum_required(VERSION 3.20)
project(Curves VERSION 1.0)
add_library(curves_compiler_flags INTERFACE)

add_subdirectory(libs/CurvesLib)
add_executable(Curves main.cpp)
target_link_libraries(Curves curves_compiler_flags CurvesLib)
add_custom_command(TARGET Curves POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:CurvesLib>
        $<TARGET_FILE_DIR:Curves>)