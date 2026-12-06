# ============ 源码 ============
add_executable(xexe_case_sampleimage
    启动.cpp
)

target_include_directories(xexe_case_sampleimage
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

set_target_properties(xexe_case_sampleimage PROPERTIES OUTPUT_NAME "用例_渲染几何三角")

# ============ 依赖 ============
target_link_libraries(xexe_case_sampleimage
    PUBLIC
        SDL3-static
)
