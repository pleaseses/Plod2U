#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

import 引擎核心;
import 字符;

class 引擎_渲染器绘制 : public 引擎 {
public:
    using 引擎::引擎;
};

int main(int 参数一, char* 参数二[])
{
    (void)参数一;
    (void)参数二;

    打印字符串对应的UTF8("ABC你好xyz");

    return 0;
}
