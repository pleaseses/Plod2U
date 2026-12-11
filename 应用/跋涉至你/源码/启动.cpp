module;

#include <SDL3/SDL_main.h>

module 引擎核心;

int main(int 参数一, char* 参数二[]) {
    引擎 引擎 = 引擎();
    引擎.初始化();
    引擎.维持窗口();

	return 0;
}
