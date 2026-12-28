# ============ 源码 ============
add_executable(xexe_uintTest_rendererPaint
    启动.cpp
)

set_target_properties(xexe_uintTest_rendererPaint PROPERTIES OUTPUT_NAME "单元测试_渲染器绘制")

target_include_directories(xexe_uintTest_rendererPaint
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# 编译时严格告警。intellisense识别不了模块，不启用
target_compile_options(xexe_uintTest_rendererPaint PRIVATE /W4)

add_test(NAME xut_rendererPaint COMMAND xexe_uintTest_rendererPaint)
set_tests_properties(xut_rendererPaint PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_uintTest_rendererPaint
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
)
