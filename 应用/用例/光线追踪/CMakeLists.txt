# ============ 源码 ============
add_executable(xexe_case_rayTracing
    启动.cpp
)
set_target_properties(xexe_case_rayTracing PROPERTIES OUTPUT_NAME "用例_光线追踪")

target_include_directories(xexe_case_rayTracing
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# ============ 依赖 ============
target_link_libraries(xexe_case_rayTracing
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
)
