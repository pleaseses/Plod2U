# ============ 源码 ============
add_executable(xexe_uintTest_renderCharacter
    启动.cpp
)

set_target_properties(xexe_uintTest_renderCharacter PROPERTIES OUTPUT_NAME "单元测试_字符渲染")

target_include_directories(xexe_uintTest_renderCharacter
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# 编译时严格告警
target_compile_options(xexe_uintTest_renderCharacter PRIVATE /W4)

add_test(NAME xut_renderCharacter COMMAND xexe_uintTest_renderCharacter)
set_tests_properties(xut_renderCharacter PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_uintTest_renderCharacter
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
        xlib_character
)
