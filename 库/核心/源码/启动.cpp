#include <SDL3/SDL.h>

#define 窗口宽 800
#define 窗口长 1200

int 测试(void)
{
    SDL_Log("SDL3世界");

    SDL_Window* 窗口 = SDL_CreateWindow("Plod2U", 窗口长, 窗口宽, SDL_WINDOW_RESIZABLE);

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

    SDL_DestroyWindow(窗口);
    SDL_Quit();
    return 0;
}