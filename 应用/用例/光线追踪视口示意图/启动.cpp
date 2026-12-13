#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

import 引擎核心;

class 单浮点颜色 : public SDL_FColor {
    public:
        float 获取红(void) const
        {
            return this->r;
        }
        float 获取绿(void) const
        {
            return this->g;
        }
        float 获取蓝(void) const
        {
            return this->b;
        }
        float 获取显(void) const
        {
            return this->a;
        }
};

class 引擎_光线追踪视口示意图 : public 引擎{
    public:
        using 引擎::引擎;

        void 绘制底色到缓存(单浮点颜色 底色={ 1, 1, 1, 1 })
        {
            SDL_SetRenderDrawColorFloat(
                获取渲染器(), 底色.获取红(), 底色.获取绿(), 底色.获取蓝(), 底色.获取显());
            SDL_RenderClear(获取渲染器());
        }

        void 绘制线条到缓存(float 宽度, float 起点横坐标, float 起点纵坐标, float 终点横坐标, float 终点纵坐标,
            单浮点颜色 颜色 = { 0, 0, 0, 1 })
        {
            constexpr int 顶点个数 = 3;

            SDL_Vertex 顶点组_左三角[顶点个数]{};
            // 左下
            顶点组_左三角[0].position = { 起点横坐标 + 宽度 / 2, 起点纵坐标 - 宽度 / 2 };
            // 右上
            顶点组_左三角[1].position = { 起点横坐标 - 宽度 / 2, 起点纵坐标 + 宽度 / 2 };
            顶点组_左三角[2].position = { 终点横坐标 + 宽度 / 2, 终点纵坐标 - 宽度 / 2 };
            顶点组_左三角[0].color = { 颜色 };
            顶点组_左三角[1].color = { 颜色 };
            顶点组_左三角[2].color = { 颜色 };
            SDL_RenderGeometry(获取渲染器(), nullptr, 顶点组_左三角, 顶点个数, nullptr, 0);
            SDL_Vertex 顶点组_右三角[顶点个数]{};
            顶点组_右三角[0].position = { 起点横坐标 - 宽度 / 2, 起点纵坐标 + 宽度 / 2 };
            顶点组_右三角[1].position = { 终点横坐标 + 宽度 / 2, 终点纵坐标 - 宽度 / 2 };
            顶点组_右三角[2].position = { 终点横坐标 - 宽度 / 2, 终点纵坐标 + 宽度 / 2 };
            顶点组_右三角[0].color = { 颜色 };
            顶点组_右三角[1].color = { 颜色 };
            顶点组_右三角[2].color = { 颜色 };
            SDL_RenderGeometry(获取渲染器(), nullptr, 顶点组_右三角, 顶点个数, nullptr, 0);
        }
};

int main(int 参数一, char* 参数二[])
{
    constexpr int 窗口横宽 = 800, 窗口纵高 = 450;
    引擎_光线追踪视口示意图 光线追踪视口示意图 = { 窗口横宽, 窗口纵高 };

    光线追踪视口示意图.初始化窗口和渲染器();

    光线追踪视口示意图.绘制底色到缓存();
    光线追踪视口示意图.绘制线条到缓存(5, 0, 0, 400, 400);

    光线追踪视口示意图.获取表面并输出缓存图("临时_测试结果/光线追踪视口示意图.png");

    光线追踪视口示意图.推送缓存到窗口();

    光线追踪视口示意图.维持窗口();

    return 0;
}
