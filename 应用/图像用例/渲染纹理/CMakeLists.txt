# ============ 源码 ============
add_executable(xexe_imageCase_texture
    启动.cpp
)
set_target_properties(xexe_imageCase_texture PROPERTIES OUTPUT_NAME "图像用例_渲染纹理")

target_include_directories(xexe_imageCase_texture
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

add_test(NAME xcase_texture COMMAND xexe_imageCase_texture)
set_tests_properties(xcase_texture PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_imageCase_texture
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
)
