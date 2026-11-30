set(vision_dir "$ENV{PNX_VISION_DIR}")
set(deps_dir "${CMAKE_CURRENT_LIST_DIR}/../deps")

list(APPEND ADD_SRCS "${vision_dir}/app/tools/app-test/main.cpp")
foreach(module IN ITEMS camera controller adapter serial display)
    file(GLOB sources CONFIGURE_DEPENDS "${vision_dir}/${module}/src/*.cpp")
    list(APPEND ADD_SRCS ${sources})
    list(APPEND ADD_INCLUDE "${vision_dir}/${module}/include")
endforeach()
foreach(module IN ITEMS config detection pose tracking pipeline)
    file(GLOB_RECURSE sources CONFIGURE_DEPENDS
        "${vision_dir}/pipeline/src/${module}/*.cpp")
    list(APPEND ADD_SRCS ${sources})
    list(APPEND ADD_PRIVATE_INCLUDE "${vision_dir}/pipeline/src/${module}")
endforeach()
list(APPEND ADD_INCLUDE
    "${vision_dir}/pipeline/include"
    "${deps_dir}/opencv/include"
    "${deps_dir}/apriltag/include"
)
list(APPEND ADD_STATIC_LIB "${deps_dir}/apriltag/lib/libapriltag.a")
foreach(module IN ITEMS calib3d features2d flann)
    list(APPEND ADD_DYNAMIC_LIB "${deps_dir}/opencv/lib/libopencv_${module}.so.409")
endforeach()
list(APPEND ADD_REQUIREMENTS vision opencv FFmpeg sophgo-middleware pthread m)

register_component()
target_compile_features(main PRIVATE cxx_std_17)