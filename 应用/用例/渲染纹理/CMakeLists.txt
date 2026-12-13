# ============ 源码 ============
add_executable(xexe_case_texture
    启动.cpp
)
set_target_properties(xexe_case_texture PROPERTIES OUTPUT_NAME "用例_渲染纹理")

target_include_directories(xexe_case_texture
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

add_test(NAME xtest_texture COMMAND xexe_case_texture)
set_tests_properties(xtest_texture PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_case_texture
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
)
