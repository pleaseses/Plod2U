#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

static void 绘制渲染灰底和三角(SDL_Renderer* 渲染器)
{
    constexpr int 三角形长 = 100;
    constexpr float 灰[] = { 0.5, 0.5, 0.5, 1.0 };
    constexpr SDL_FColor 红色 = { 1.0f, 0.0f, 0.0f, 1.0f };
    constexpr SDL_FColor 绿色 = { 0.0f, 1.0f, 0.0f, 1.0f };
    constexpr SDL_FColor 蓝色 = { 0.0f, 0.0f, 1.0f, 1.0f };

    SDL_SetRenderDrawColorFloat(渲染器, 灰[0], 灰[1], 灰[2], 灰[3]);
    SDL_RenderClear(渲染器);

    constexpr int 顶点个数 = 3;
    SDL_Vertex 顶点组[顶点个数]{};
    顶点组[0].position = { 0, 0 };
    顶点组[1].position = { 0, 三角形长 };
    顶点组[2].position = { 三角形长, 0 };
    顶点组[0].color = { 红色 };
    顶点组[1].color = { 绿色 };
    顶点组[2].color = { 蓝色 };
    SDL_RenderGeometry(渲染器, nullptr, 顶点组, 顶点个数, nullptr, 0);
}

int main(int 参数一, char* 参数二[])
{
    constexpr int 窗口长 = 128, 窗口宽 = 128;

    SDL_Window* 窗口 = SDL_CreateWindow("Plod2U", 窗口长, 窗口宽, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* 渲染器 = SDL_CreateRenderer(窗口, nullptr);

    绘制渲染灰底和三角(渲染器);

    SDL_Surface* 表面 = SDL_RenderReadPixels(渲染器, nullptr);
    SDL_SavePNG(表面, "临时_测试结果/渲染几何三角.png");

    SDL_RenderPresent(渲染器);

    #ifndef PLOD2U_RUN_TESTS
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
    #endif

    SDL_DestroySurface(表面);
    SDL_DestroyRenderer(渲染器);
    SDL_DestroyWindow(窗口);
    SDL_Quit();

    return 0;
}
