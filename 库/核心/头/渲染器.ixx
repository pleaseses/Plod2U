module;

#include <vector>

#include <SDL3/SDL.h>

export module 渲染器;

import 二维向量;
import 画布;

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
        float 反转第二坐标(float 坐标值) const;

    public:
        画布 活跃画布;

        void 创建(SDL_Window* 窗口);
        void 销毁(void);
        SDL_Renderer* 获取(void) const;

        void 新增一点到活跃笔划(渲染点& 新增点);
        void 移动活跃笔划进历史笔划组(void);

        void 输出所有笔划(void) const;
        void 绘制(笔划 待绘制笔划, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;
        void 绘制所有笔划(void) const;
        void 绘制底色到缓存(单浮点颜色 底色 = { 1, 1, 1, 1 }) const;

        void 绘制方形沿坐标轴(const 二维向量 位置, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;
        void 绘制线条到缓存(二维向量 点一, 二维向量 点二, float 宽度 = 4, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;
        void 绘制箭头到缓存(二维向量 点一, 二维向量 点二, float 宽度 = 4, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;
};
