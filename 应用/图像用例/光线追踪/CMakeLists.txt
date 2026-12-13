# ============ 源码 ============
add_executable(xexe_imageCase_rayTracing
    启动.cpp
)

set_target_properties(xexe_imageCase_rayTracing PROPERTIES OUTPUT_NAME "图像用例_光线追踪")

target_include_directories(xexe_imageCase_rayTracing
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# 编译时严格告警。intellisense识别不了模块，不启用
target_compile_options(xexe_imageCase_rayTracing PRIVATE /W4)

add_test(NAME xcase_rayTracing COMMAND xexe_imageCase_rayTracing)
set_tests_properties(xcase_rayTracing PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_imageCase_rayTracing
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
)
