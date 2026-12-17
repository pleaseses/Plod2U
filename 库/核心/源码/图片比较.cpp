module;

#include <SDL3/SDL.h>

module 图片比较;

float 比较两个表面的相似度(SDL_Surface *表面一, SDL_Surface* 表面二)
{
    if (!表面一) {
        SDL_Log("表面一不存在，无法比较");
        return 0;
    }
    if (!表面二) {
        SDL_Log("表面二不存在，无法比较");
        return 0;
    }
    if (表面一->w != 表面二->w) {
        SDL_Log("两个表面横宽不相等，无法比较");
        return 0;
    }
    if (表面一->h != 表面二->h) {
        SDL_Log("两个表面纵高不相等，无法比较");
        return 0;
    }
    int 横宽 = 表面一->w;
    int 纵高 = 表面一->h;

    纹理像素缓冲区 像素组一 { 表面一->pixels, 纵高, 横宽 };
    纹理像素缓冲区 像素组二 { 表面二->pixels, 纵高, 横宽 };

    int 总个数 = 横宽 * 纵高;
    int 不等个数 = 0;
    for (int 纵坐标 = 0; 纵坐标 < 纵高; 纵坐标++) {
        for (int 横坐标 = 0; 横坐标 < 横宽; 横坐标++) {
            int 颜色一 = 像素组一.读取红绿蓝显(纵坐标, 横坐标);
            int 颜色二 = 像素组二.读取红绿蓝显(纵坐标, 横坐标);
            if (颜色一 != 颜色二) {
                不等个数 ++;
            }
        }
    }
    return float(不等个数) / float(总个数);
}
