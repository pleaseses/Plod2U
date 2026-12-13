#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

import 引擎核心;
import 图片比较;

class 引擎_渲染纹理: public 引擎{
    public:
        using 引擎::引擎;
};

int main(int 参数一, char* 参数二[])
{
    constexpr int 窗口横宽 = 255, 窗口纵高 = 90;
    引擎_渲染纹理 渲染纹理 = { 窗口横宽, 窗口纵高 };

    渲染纹理.初始化(SDL_TEXTUREACCESS_STATIC);

    渲染纹理.申请静态像素组();
    for (int 纵坐标 = 0; 纵坐标 < 窗口纵高; 纵坐标++) {
        for (int 横坐标 = 0; 横坐标 < 窗口横宽; 横坐标++) {
            渲染纹理.设置纹理像素组红绿蓝(
                纵坐标, 横坐标,
                float(横坐标) / float(窗口横宽),
                1,
                1
            );
        }
    }
    渲染纹理.更新纹理使用纹理像素组();
    渲染纹理.获取表面并输出缓存图("临时_测试结果/渲染纹理.png");

    SDL_Surface *表面二 = SDL_LoadPNG("应用/图像用例/渲染纹理/渲染纹理.png");
    float 相似度 = 比较两个表面的相似度(渲染纹理.获取表面(), 表面二);
    if (相似度 < 0.1) {
        return 1;
    }

    渲染纹理.推送缓存到窗口();
    渲染纹理.释放静态像素组();

    渲染纹理.维持窗口();

    return 0;
}
