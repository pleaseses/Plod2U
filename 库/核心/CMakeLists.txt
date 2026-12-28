# ============ 源码 ============
add_library(xlib_core STATIC
    "数学工具/二维向量.cpp"
    "数学工具/三维向量.cpp"
    "绘制数据/画布.cpp"
    "绘制数据/渲染器.cpp"
    "源码/引擎核心.cpp"
    "源码/射线.cpp"
    "源码/光线追踪.cpp"
    "源码/图片比较.cpp"
    "源码/像素组.cpp"
    "源码/创作引擎.cpp"
)

target_include_directories(xlib_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/库/SDL
)

# 对外接口
target_sources(xlib_core
    PUBLIC
    FILE_SET modules TYPE CXX_MODULES
    FILES
        "头/二维向量.ixx"
        "头/三维向量.ixx"
        "头/画布.ixx"
        "头/引擎核心.ixx"
        "头/射线.ixx"
        "头/光线追踪.ixx"
        "头/图片比较.ixx"
        "头/渲染器.ixx"
        "头/像素组.ixx"
)

# 编译时严格告警
target_compile_options(xlib_core PRIVATE /W4)

# ============ 依赖 ============
target_link_libraries(xlib_core
    PUBLIC
        SDL3-static
)
