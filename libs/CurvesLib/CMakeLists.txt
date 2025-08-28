cmake_minimum_required(VERSION 3.20)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS Sources/*.cpp)
file(GLOB_RECURSE INCLUDES CONFIGURE_DEPENDS Includes/*.h)

set(CMAKE_CXX_STANDARD 17)
set(PCH_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/Includes/pch.h")

add_library(CurvesLib SHARED ${SOURCES} ${INCLUDES})
target_include_directories(CurvesLib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Includes")
target_link_libraries(CurvesLib PUBLIC curves_compiler_flags)
target_precompile_headers(CurvesLib PRIVATE "${PCH_HEADER}")
target_compile_definitions(CurvesLib PRIVATE CURVESLIB_EXPORTS)