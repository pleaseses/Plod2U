module;

#include <cmath>

#include <SDL3/SDL.h>

export module 引擎核心;

import 二维向量;
import 三维向量;
import 渲染器;
import 图片比较;
import 像素组;

export struct 引擎
{
    public:
        int 窗口横宽;
        int 窗口纵高;

        SDL_Window* 窗口;
        SDL_Texture* 纹理;
        SDL_Surface* 表面;
        渲染器 引擎渲染器;

        void 创建窗口(void);
        void 添加渲染器(void);
        void 添加纹理(SDL_TextureAccess 类型);
        virtual void 处理事件(SDL_Event* 事件指针, bool* 运营窗口);
        virtual void 更新自重载(void);
        void 退出(void);
        纹理像素缓冲区 纹理像素组;

        引擎(int 横宽=1600, int 纵高=900);
        int 获取窗口横宽(void) const;
        int 获取窗口纵高(void) const;
        SDL_Renderer* 获取引擎渲染器(void) const;
        SDL_Surface* 获取表面(void) const;

        void 初始化窗口和渲染器(void);
        void 初始化(SDL_TextureAccess 纹理类型=SDL_TEXTUREACCESS_STREAMING);
        void 运营窗口(void);

        void 创建静止像素组(void);
        void 创建流动像素组并锁定纹理(void);
        void 设置纹理像素组红绿蓝(int 纵坐标, int 横坐标, float 红, float 绿, float 蓝);
        void 设置纹理像素组红绿蓝(int 纵坐标, int 横坐标, 三维向量 红绿蓝);
        void 解锁纹理(void) const;
        void 更新纹理按照像素组(void) const;
        void 获取表面并输出缓存图(const char* 图像名称="获取表面并输出缓存图.png");
        void 推送缓存到窗口(void) const;

        void 绘制线条到缓存(float 宽度, 二维向量 点一, 二维向量 点二, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;
        void 绘制箭头到缓存(float 宽度, 二维向量 起点, 二维向量 终点, 单浮点颜色 颜色 = { 0, 0, 0, 1 }) const;

        float 比较和已有输出图的相似度(const char* 图像路径) const;
};

export class 创作引擎 : public 引擎
{
    private:
        画布 活跃画布;

    public:
        using 引擎::引擎;

        void 处理事件(SDL_Event* 事件指针, bool* 运营窗口);
        void 绘制新点(SDL_Event* 事件指针);
        void 处理键入(SDL_Event* 事件指针);
};