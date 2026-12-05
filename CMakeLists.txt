cmake_minimum_required(VERSION 3.18)
set(CMAKE_BUILD_RPATH_USE_ORIGIN TRUE)
include(${SDK_PATH}/tools/cmake/compile.cmake)

# MaixCDK 只为这个工程注册 App 私有的 OpenCV 组件。
set(pnx_opencv_component "${CMAKE_CURRENT_LIST_DIR}/cmake/opencv")
macro(add_subdirectory source)
    if("${source}" STREQUAL "${SDK_PATH}/components/3rd_party/opencv")
        _add_subdirectory("${pnx_opencv_component}" ${ARGN})
    else()
        _add_subdirectory(${ARGV})
    endif()
endmacro()
add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${pnx_opencv_component}/sdk_abi.hpp>")
project(${PROJECT_ID})

if(NOT PLATFORM_MAIXCAM)
    message(FATAL_ERROR "Build this app with -p maixcam")
endif()