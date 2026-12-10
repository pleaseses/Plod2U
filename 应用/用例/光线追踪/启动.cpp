#include <SDL3/SDL_main.h>
#include "引擎核心.h"

class 引擎_光线追踪: public 引擎{
    public:
        using 引擎::引擎;

    protected:
        void 更新自重载(void) override
        {
            获取并锁定流动像素纹理();
            for (int 纵坐标 = 0; 纵坐标 < this->窗口纵高; ++纵坐标) {
                for (int 横坐标 = 0; 横坐标 < this->窗口横宽; ++横坐标)
                {
                    float 纵比例 = float(纵坐标) / float(窗口纵高);
                    this->纹理像素组.设置红绿栏显(
                        纵坐标, 横坐标,
                        纵比例,
                        1,
                        1,
                        1
                    );
                }
            }
            解锁纹理();
            更新纹理();
            推送缓存到窗口();
        }
};

int main(int 参数一, char* 参数二[])
{
    constexpr int 窗口横宽 = 1600, 窗口纵高 = 900;
    引擎_光线追踪 光线追踪 = { 窗口横宽, 窗口纵高 };
    光线追踪.初始化();
    光线追踪.维持窗口();
    return 0;
}
