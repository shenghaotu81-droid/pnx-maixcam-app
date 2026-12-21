set(vision_dir "$ENV{PNX_VISION_DIR}")
set(deps_dir "${CMAKE_CURRENT_LIST_DIR}/../deps")

set(app_test_dir "${vision_dir}/app/tools/app-test")
list(APPEND ADD_SRCS
    "${app_test_dir}/src/main.cpp"
    "${app_test_dir}/src/config_loader.cpp"
)
list(APPEND ADD_PRIVATE_INCLUDE "${app_test_dir}/include")
foreach(module IN ITEMS camera controller adapter localization serial display app)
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
list(APPEND ADD_REQUIREMENTS vision opencv FFmpeg sophgo-middleware pthread m)

register_component()
target_compile_features(main PRIVATE cxx_std_17)
