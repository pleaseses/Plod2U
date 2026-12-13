# ============ 源码 ============
add_executable(xexe_case_geometry_triangle
    启动.cpp
)

target_include_directories(xexe_case_geometry_triangle
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

set_target_properties(xexe_case_geometry_triangle PROPERTIES OUTPUT_NAME "用例_渲染几何三角")

add_test(NAME xtest_geometry_triangle COMMAND xexe_case_geometry_triangle)
set_tests_properties(xtest_geometry_triangle PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_case_geometry_triangle
    PUBLIC
        SDL3-static
)
