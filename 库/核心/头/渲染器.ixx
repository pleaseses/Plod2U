module;

#include <SDL3/SDL.h>

export module 渲染器;

import 二维向量;

export class 单浮点颜色 : public SDL_FColor {
public:
        float 获取红(void) const;
        float 获取绿(void) const;
        float 获取蓝(void) const;
        float 获取显(void) const;
};

export class 渲染器 {
    private:
        SDL_Renderer* 元渲染器 = nullptr;
    public:
        void 创建(SDL_Window* 窗口);
        void 销毁(void);

        SDL_Renderer* 获取(void) const;
        void 绘制底色到缓存(单浮点颜色 底色 = { 1, 1, 1, 1 }) const;
        void 绘制线条到缓存(float 宽度, 二维向量 点一, 二维向量 点二, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;
        void 绘制箭头到缓存(float 宽度, 二维向量 点一, 二维向量 点二, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;
};
