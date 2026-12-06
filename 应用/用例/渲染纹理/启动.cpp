#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int 参数一, char* 参数二[])
{
    constexpr int 窗口横宽 = 255, 窗口纵高 = 90;
    constexpr Uint32 行跨度 = 窗口横宽 * sizeof(Uint32);

    SDL_Window* 窗口 = SDL_CreateWindow("Plod2U", 窗口横宽, 窗口纵高, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* 渲染器 = SDL_CreateRenderer(窗口, nullptr);

    Uint32 像素组[窗口横宽 * 窗口纵高];
    for (int 横坐标 = 0; 横坐标 < 窗口横宽; 横坐标++) {
        for (int 纵坐标 = 0; 纵坐标 < 窗口纵高; 纵坐标++) {
            像素组[纵坐标 * 窗口横宽 + 横坐标] = 横坐标 << 24 | 0xFF << 16 | 0xFF << 8 | 0xFF;
        }
    }

    SDL_Texture* 纹理 = SDL_CreateTexture(渲染器, SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STATIC, 窗口横宽, 窗口纵高);
    SDL_UpdateTexture(纹理, nullptr, 像素组, 行跨度);
    SDL_RenderTexture(渲染器, 纹理, nullptr, nullptr);

    SDL_Surface* 表面 = SDL_RenderReadPixels(渲染器, nullptr);
    SDL_SavePNG(表面, "渲染纹理.png");

    SDL_RenderPresent(渲染器);

    SDL_Event 事件 = {};
    bool 继续循环 = true;

    while (继续循环) {
        SDL_WaitEvent(&事件);

        switch (事件.type) {
            case SDL_EVENT_QUIT: {
                继续循环 = false;
                break;
            }
        }
    }

    SDL_DestroyTexture(纹理);
    SDL_DestroyRenderer(渲染器);
    SDL_DestroyWindow(窗口);
    SDL_Quit();

    return 0;
}
