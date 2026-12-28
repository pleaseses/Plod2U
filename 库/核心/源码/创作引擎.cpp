module;

#include <windows.h>
#include <format>
#include <cstdio>
#include <SDL3/SDL.h>

module 引擎核心;

void 创作引擎::处理事件(SDL_Event* 事件指针, bool* 运营窗口)
{
    while (SDL_PollEvent(事件指针)) {
        switch (事件指针->type) {
            case SDL_EVENT_QUIT : { *运营窗口 = false; break; }
            case SDL_EVENT_MOUSE_BUTTON_DOWN :  { 绘制新点(事件指针); break; }
            case SDL_EVENT_KEY_DOWN :           { 处理键入(事件指针); break; }
        }
    }
}

void 创作引擎::绘制新点(SDL_Event* 事件指针)
{
    constexpr 单浮点颜色 灰底 {0.5, 0.5, 0.5, 1};
    引擎渲染器.绘制底色到缓存(灰底);

    if (事件指针->button.button == SDL_BUTTON_RIGHT) {
        引擎渲染器.移动活跃笔划进历史笔划组();
    }

    渲染点 新增点{ 事件指针 };
    引擎渲染器.新增一点到活跃笔划(新增点);

    引擎渲染器.绘制所有笔划();

    推送缓存到窗口();
}

void 创作引擎::处理键入(SDL_Event* 事件指针)
{
    if (事件指针->key.key == SDLK_O) {
        引擎渲染器.活跃画布.打印活跃笔划();
    }
}
