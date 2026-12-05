set(archive "${CMAKE_CURRENT_LIST_DIR}/opencv-4.10.0-maixcam-rvv.tar.gz")
set(root "${CMAKE_BINARY_DIR}/opencv-maixcam-rvv")
set(manifest "${root}/bundle.sha256")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${archive}")

file(SHA256 "${archive}" digest)
if(EXISTS "${manifest}")
    file(READ "${manifest}" installed_digest)
endif()
if(NOT "${digest}" STREQUAL "${installed_digest}")
    file(MAKE_DIRECTORY "${root}")
    file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${root}")
    file(WRITE "${manifest}" "${digest}")
endif()

# MaixCDK 会复用旧的打包目录。移除升级前的 OpenCV 库产物。
file(GLOB legacy_libs "${CMAKE_BINARY_DIR}/dl_lib/libopencv_*.so.409"
    "${PROJECT_DIST_DIR}/${PROJECT_ID}_release/dl_lib/libopencv_*.so.409"
    "${PROJECT_DIST_DIR}/${PROJECT_ID}_debug/dl_lib/libopencv_*.so.409")
if(legacy_libs)
    file(REMOVE ${legacy_libs})
endif()

list(APPEND ADD_INCLUDE "${root}/include/opencv4")
foreach(module IN ITEMS core imgproc imgcodecs highgui video calib3d features2d flann)
    file(CREATE_LINK "libopencv_${module}.so.410" "${root}/lib/libopencv_${module}.so" SYMBOLIC)
    list(APPEND ADD_DYNAMIC_LIB "${root}/lib/libopencv_${module}.so.410")
endforeach()
list(APPEND ADD_REQUIREMENTS pthread dl)
register_component()
