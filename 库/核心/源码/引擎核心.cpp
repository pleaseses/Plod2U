module;

#include <cmath>
#include <cassert>

#include <SDL3/SDL.h>

module 引擎核心;

引擎::引擎(int 横宽, int 纵高) {
    窗口横宽 = 横宽;
    窗口纵高 = 纵高;

    纹理像素组 = 纹理像素缓冲区{};
    窗口 = nullptr;
    纹理 = nullptr;
    表面 = nullptr;
}

void 引擎::初始化窗口和渲染器(void)
{
    创建窗口();
    添加渲染器();
}

void 引擎::初始化(SDL_TextureAccess 纹理类型)
{
    创建窗口();
    添加渲染器();
    添加纹理(纹理类型);
}

void 引擎::创建窗口(void)
{
    窗口 = SDL_CreateWindow("Plod2U", 窗口横宽, 窗口纵高, SDL_WINDOW_RESIZABLE);
}

void 引擎::添加渲染器(void)
{
    引擎渲染器.创建(窗口);
}

void 引擎::添加纹理(SDL_TextureAccess 类型)
{
    纹理 = SDL_CreateTexture(获取引擎渲染器(), SDL_PIXELFORMAT_RGBA8888, 类型, 窗口横宽, 窗口纵高);
}

void 引擎::退出(void)
{
    if (纹理 != nullptr) {
        SDL_DestroyTexture(纹理);
        纹理 = nullptr;
    }
    引擎渲染器.销毁();
    if (窗口 != nullptr) {
        SDL_DestroyWindow(窗口);
        窗口 = nullptr;
    }
    SDL_Log(SDL_GetError());
    SDL_Quit();
}

void 引擎::更新自重载(void)
{
    return;
}

void 引擎::维持窗口(void)
{
    #ifdef PLOD2U_RUN_TESTS
        更新自重载();
        退出();
        return;
    #endif

    #ifndef PLOD2U_RUN_TESTS
    SDL_Event 事件 = {};
    bool 继续循环 = true;
    while (继续循环) {
        while (SDL_PollEvent(&事件)) {
            switch (事件.type) {
                case SDL_EVENT_QUIT: {
                    继续循环 = false;
                    break;
                }
            }
        }
        更新自重载();
    }
    退出();
    return;
    #endif
}

int 引擎::获取窗口纵高(void) const
{
    return 窗口纵高;
}

int 引擎::获取窗口横宽(void) const
{
    return 窗口横宽;
}

SDL_Renderer* 引擎::获取引擎渲染器(void) const
{
    return 引擎渲染器.获取();
}

SDL_Surface* 引擎::获取表面(void) const
{
    return 表面;
}

void 引擎::创建静止像素组(void) { 纹理像素组 = 纹理像素缓冲区(窗口纵高, 窗口横宽); }
void 引擎::创建流动像素组并锁定纹理(void) { 纹理像素组 = 纹理像素缓冲区(纹理); }

void 引擎::解锁纹理(void) const
{
    SDL_UnlockTexture(纹理);
}

void 引擎::更新纹理按照像素组(void) const
{
    if (纹理像素组.为空()) {
        SDL_Log("[错误]未初始化像素组,无法更新纹理按照像素组");
        return;
    }
    SDL_UpdateTexture(纹理, nullptr, 纹理像素组.获取元像素组指针(), 窗口横宽 * sizeof(Uint32));
    SDL_RenderTexture(获取引擎渲染器(), 纹理, nullptr, nullptr);
}

void 引擎::推送缓存到窗口(void) const
{
    SDL_RenderPresent(获取引擎渲染器());
}

void 引擎::获取表面并输出缓存图(const char* 图像名称)
{
    表面 = SDL_RenderReadPixels(获取引擎渲染器(), nullptr);
    SDL_SavePNG(表面, 图像名称);
}

void 引擎::绘制底色到缓存(单浮点颜色 底色) const
{
    引擎渲染器.绘制底色到缓存(底色);
}

void 引擎::绘制线条到缓存(float 宽度, 二维向量 点一, 二维向量 点二, 单浮点颜色 颜色) const
{
    // SDL中第二坐标正方向是向下的
    二维向量 向上坐标系点一 = 二维向量{ 点一[0], float(窗口纵高) - 点一[1] };
    二维向量 向上坐标系点二 = 二维向量{ 点二[0], float(窗口纵高) - 点二[1] };
    引擎渲染器.绘制线条到缓存(宽度, 向上坐标系点一, 向上坐标系点二, 颜色);
}

void 引擎::绘制箭头到缓存(float 宽度, 二维向量 起点, 二维向量 终点, 单浮点颜色 颜色) const
{
    // SDL中第二坐标正方向是向下的
    二维向量 向上坐标系起点 = 二维向量{ 起点[0], float(窗口纵高) - 起点[1] };
    二维向量 向上坐标系终点 = 二维向量{ 终点[0], float(窗口纵高) - 终点[1] };
    引擎渲染器.绘制箭头到缓存(宽度, 向上坐标系起点, 向上坐标系终点, 颜色);
}

float 引擎::比较和已有输出图的相似度(const char* 图像路径) const
{
    SDL_Surface* 表面二 = SDL_LoadPNG(图像路径);
    return 比较两个表面的相似度(获取表面(), 表面二);
}

void 引擎::设置纹理像素组红绿蓝(int 纵坐标, int 横坐标, float 红, float 绿, float 蓝)
{
    纹理像素组.设置红绿蓝(纵坐标, 横坐标, 红, 绿, 蓝);
}

void 引擎::设置纹理像素组红绿蓝(int 纵坐标, int 横坐标, 三维向量 红绿蓝)
{
    纹理像素组.设置红绿蓝(纵坐标, 横坐标, 红绿蓝);
}
