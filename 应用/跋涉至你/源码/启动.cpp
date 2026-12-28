#include <vector>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

import 引擎核心;
import 二维向量;

int main(int 参数一, char* 参数二[]) {
    (void)参数一;
    (void)参数二;
    
    创作引擎 引擎 = { 100, 100 };
    引擎.初始化();

    引擎.引擎渲染器.绘制底色到缓存();

    引擎.运营窗口();

	return 0;
}
