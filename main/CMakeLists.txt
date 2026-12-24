set(vision_dir "$ENV{PNX_VISION_DIR}")
set(deps_dir "${CMAKE_CURRENT_LIST_DIR}/../deps")

# 正式入口单独加入，app/src 下的动作和主程序组件随各库一起编译。
list(APPEND ADD_SRCS "${vision_dir}/app/main.cpp")
foreach(module IN ITEMS camera controller adapter localization serial display gyro app)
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
    "${deps_dir}/apriltag/include"
)
list(APPEND ADD_STATIC_LIB "${deps_dir}/apriltag/lib/libapriltag.a")
list(APPEND ADD_REQUIREMENTS vision opencv FFmpeg sophgo-middleware peripheral pthread m)

register_component()
target_compile_features(main PRIVATE cxx_std_17)
