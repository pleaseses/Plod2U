# ============ 源码 ============
add_library(xlib_core STATIC
    源码/引擎核心.cpp
)

target_include_directories(xlib_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/头
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# ============ 依赖 ============
target_link_libraries(xlib_core
    PUBLIC
        SDL3-static
)
