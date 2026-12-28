# ============ 源码 ============
add_library(xlib_character STATIC
    "字符.cpp"
)

target_include_directories(xlib_character
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# 对外接口
target_sources(xlib_character
    PUBLIC
    FILE_SET modules TYPE CXX_MODULES
    FILES
        "头/字符.ixx"
)

# 编译时严格告警
target_compile_options(xlib_character PRIVATE /W4)

# ============ 依赖 ============
target_link_libraries(xlib_character
    PUBLIC
        SDL3-static
)
