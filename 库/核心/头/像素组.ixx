module;

#include <SDL3/SDL.h>

export module 像素组;

import 三维向量;

export class 纹理像素缓冲区
{
    private:
        int 纵轴像素个数;
        int 横轴像素个数;
        bool 需要释放;

    public:
        Uint32* 元像素组;

        void 释放元像素组如果需要(void);
        纹理像素缓冲区(void);
        纹理像素缓冲区(int 纵像素个数, int 横像素个数);
        纹理像素缓冲区(void* 像素组指针, int 纵像素个数, int 横像素个数);
        纹理像素缓冲区(SDL_Texture* 纹理);
        ~纹理像素缓冲区(void);
        Uint32* operator[](int 纵坐标);
        纹理像素缓冲区& operator=(const 纹理像素缓冲区& 原缓冲区);

        bool 为空(void) const;
        Uint32* 获取元像素组指针(void) const;

        void 创建静止像素组(int 像素个数);

        void 设置红绿蓝显(int 纵坐标, int 横坐标, float 红, float 绿, float 蓝, float 显);
        void 设置红绿蓝(int 纵坐标, int 横坐标, float 红, float 绿, float 蓝);
        void 设置红绿蓝(int 纵坐标, int 横坐标, 三维向量 红绿蓝);

        int 读取红绿蓝显(int 纵坐标, int 横坐标) const;
};
