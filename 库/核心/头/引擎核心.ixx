module;

#include <cmath>
#include <SDL3/SDL.h>

export module 引擎核心;

import 三维向量;

export class 纹理像素缓冲区
{
    private:
        int 内部实际单行元素个数;

    public:
        Uint32* 像素组;

        纹理像素缓冲区(void) :
            像素组(nullptr),
            内部实际单行元素个数(0)
        {}
        纹理像素缓冲区(void *像素组指针, int 行跨度) :
            像素组(static_cast<Uint32 *>(像素组指针)),
            内部实际单行元素个数(行跨度)
        {}

        Uint32* operator[](int 纵坐标);

        void 设置红绿蓝显(int 纵坐标, int 横坐标, double 红, double 绿, double 蓝, double 显);
        void 设置红绿蓝(int 纵坐标, int 横坐标, double 红, double 绿, double 蓝);
        void 设置红绿蓝(int 纵坐标, int 横坐标, 三维向量 红绿蓝);

        int 读取红绿蓝显(int 纵坐标, int 横坐标) const;
};

export struct 引擎
{
    private:
        int 窗口横宽;
        int 窗口纵高;

        SDL_Window* 窗口;
        SDL_Renderer* 渲染器;
        SDL_Texture* 纹理;
        SDL_Surface* 表面;
        纹理像素缓冲区 纹理像素组;

        void 创建窗口(void);
        void 添加渲染器(void);
        void 添加纹理(SDL_TextureAccess 类型);
        virtual void 更新自重载(void);
        void 退出(void);

    public:

        引擎(int 横宽=1600, int 纵高=900);
        int 获取窗口横宽(void) const;
        int 获取窗口纵高(void) const;
        SDL_Renderer* 获取渲染器(void) const;
        SDL_Surface* 获取表面(void) const;

        void 初始化窗口和渲染器(void);
        void 初始化(SDL_TextureAccess 纹理类型=SDL_TEXTUREACCESS_STREAMING);
        void 维持窗口(void);

        void 获取并锁定流动像素纹理(void);
        void 申请静态像素组(void);
        void 释放静态像素组(void);
        void 设置纹理像素组红绿蓝(int 纵坐标, int 横坐标, double 红, double 绿, double 蓝);
        void 设置纹理像素组红绿蓝(int 纵坐标, int 横坐标, 三维向量 红绿蓝);

        void 解锁纹理(void) const;
        void 更新纹理使用纹理像素组(void) const;
        void 获取表面并输出缓存图(const char* 图像名称="获取表面并输出缓存图.png");
        void 推送缓存到窗口(void) const;
};
