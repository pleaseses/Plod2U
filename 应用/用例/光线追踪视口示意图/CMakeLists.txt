# ============ 源码 ============
add_executable(xexe_case_raytracing_viewport
    启动.cpp
)
set_target_properties(xexe_case_raytracing_viewport PROPERTIES OUTPUT_NAME "用例_光线追踪视口示意图")

target_include_directories(xexe_case_raytracing_viewport
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

add_test(NAME xtest_raytracing_viewport COMMAND xexe_case_raytracing_viewport)
set_tests_properties(xtest_raytracing_viewport PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# ============ 依赖 ============
target_link_libraries(xexe_case_raytracing_viewport
    PUBLIC
        SDL3-static
    PRIVATE
        xlib_core
)
