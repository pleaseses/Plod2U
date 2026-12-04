# ============ 源码 ============
add_executable(xexe_Plod2U 源码/启动.cpp)
set_target_properties(xexe_Plod2U PROPERTIES OUTPUT_NAME "跋涉至你")

target_include_directories(xlib_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/头
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# ============ 依赖 ============
target_link_libraries(xexe_Plod2U
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core)
