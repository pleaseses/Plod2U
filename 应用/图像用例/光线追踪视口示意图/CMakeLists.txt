# ============ 源码 ============
add_executable(xexe_imageCase_rayTracing_viewport
    启动.cpp
)
set_target_properties(xexe_imageCase_rayTracing_viewport PROPERTIES OUTPUT_NAME "图像用例_光线追踪视口示意图")

target_include_directories(xexe_imageCase_rayTracing_viewport
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

add_test(NAME xcase_raytracing_viewport COMMAND xexe_imageCase_rayTracing_viewport)
set_tests_properties(xcase_raytracing_viewport PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_imageCase_rayTracing_viewport
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
)
