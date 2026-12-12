# ============ 源码 ============
add_executable(xexe_Plod2U
    源码/启动.cpp
)

set_target_properties(xexe_Plod2U PROPERTIES OUTPUT_NAME "跋涉至你")

target_include_directories(xlib_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# 编译时严格告警。intellisense识别不了模块，不启用
target_compile_options(xexe_Plod2U PRIVATE /W4)

# ============ 依赖 ============
target_link_libraries(xexe_Plod2U
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core)
