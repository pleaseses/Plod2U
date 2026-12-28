cmake_minimum_required(VERSION 3.28)

project(Plod2U VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
    add_compile_options(/Zc:preprocessor)
endif()

# 测试可执行程序
if(PLOD2U_C_RUN_TESTS)
    add_compile_definitions(PLOD2U_RUN_TESTS)
    enable_testing()
endif()

if(PLOD2U_C_BUILD_TESTS)
    add_subdirectory(应用/图像用例/渲染几何三角)
    add_subdirectory(应用/图像用例/渲染纹理)
    add_subdirectory(应用/图像用例/光线追踪)
    add_subdirectory(应用/图像用例/光线追踪视口示意图)
    add_subdirectory(应用/单元测试/渲染器绘制)
    add_subdirectory(应用/单元测试/字符渲染)
endif()


# 静态库
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
add_subdirectory(库/SDL EXCLUDE_FROM_ALL)
add_subdirectory(库/核心)
add_subdirectory(库/字符)

# 正式可执行程序
add_subdirectory(应用/跋涉至你)
