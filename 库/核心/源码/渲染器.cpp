module;

#include <SDL3/SDL.h>

module 渲染器;

float 单浮点颜色::获取红(void) const { return this->r; }
float 单浮点颜色::获取绿(void) const { return this->g; }
float 单浮点颜色::获取蓝(void) const { return this->b; }
float 单浮点颜色::获取显(void) const { return this->a; }

void 渲染器::绘制底色到缓存(单浮点颜色 底色) const
{
    SDL_SetRenderDrawColorFloat(
        元渲染器, 底色.获取红(), 底色.获取绿(), 底色.获取蓝(), 底色.获取显());
    SDL_RenderClear(元渲染器);
}

static void 绘制四边形以前两个元素连线为对角线(SDL_Renderer* 渲染器, const SDL_Vertex *点组, const int 点个数)
{
    constexpr int 顶点个数 = 6;
    int 三角形索引组[顶点个数]{
        0, 1, 2,
        0, 1, 3
    };
    SDL_RenderGeometry(渲染器, nullptr, 点组, 点个数, 三角形索引组, 顶点个数);
}

static void 绘制四边形以前两个元素连线为边(SDL_Renderer* 渲染器, const SDL_Vertex* 点组, const int 点个数)
{
    constexpr int 顶点个数 = 6;
    int 三角形索引组[顶点个数]{
        0, 1, 2,
        1, 2, 3
    };
    SDL_RenderGeometry(渲染器, nullptr, 点组, 点个数, 三角形索引组, 顶点个数);
}

void 渲染器::绘制线条到缓存(float 宽度, 二维向量 点一, 二维向量 点二, 单浮点颜色 颜色) const
{
    二维向量 边方向 = 归一化(点二 - 点一);
    二维向量 垂直边方向 { 边方向[1], -边方向[0] };

    constexpr int 点个数 = 4;
    SDL_Vertex 点组[点个数]{};
    二维向量 偏移半宽= 垂直边方向 * 宽度 / 2;
    // 对角线
    点组[0].position = 转换(点一 + 偏移半宽);
    点组[1].position = 转换(点二 - 偏移半宽);
    // 对角线两边的点
    点组[2].position = 转换(点一 - 偏移半宽);
    点组[3].position = 转换(点二 + 偏移半宽);
    for (int 序号 = 0; 序号 < 点个数; 序号++) {
        点组[序号].color = { 颜色 };
    }
    绘制四边形以前两个元素连线为对角线(元渲染器, 点组, 点个数);
}

void 渲染器::绘制箭头到缓存(float 宽度, 二维向量 起点, 二维向量 终点, 单浮点颜色 颜色) const
{
    float 箭头高长度 = 宽度 * 4;
    float 箭头底长度 = 宽度 * 2;
    二维向量 边方向 = 归一化(终点 - 起点);
    二维向量 垂直边方向{ 边方向[1], -边方向[0] };

    constexpr int 点个数 = 4;

    SDL_Vertex 主体点组[点个数]{};
    二维向量 偏移半宽 = 垂直边方向 * 宽度 / 2;
    // 起点边
    主体点组[0].position = 转换(起点 + 偏移半宽);
    主体点组[1].position = 转换(起点 - 偏移半宽);
    // 终点边
    主体点组[2].position = 转换(终点 + 偏移半宽);
    主体点组[3].position = 转换(终点 - 偏移半宽);
    for (int 序号 = 0; 序号 < 点个数; 序号++) 主体点组[序号].color = { 颜色 };
    绘制四边形以前两个元素连线为边(元渲染器, 主体点组, 点个数);

    SDL_Vertex 箭头线点组一[点个数]{};
    // 沿反方向走，再沿垂直方向走
    二维向量 箭头偏移一 = - 边方向 * 箭头高长度 + 垂直边方向 * 箭头底长度;
    二维向量 箭头偏移二 = - 边方向 * 箭头高长度 - 垂直边方向 * 箭头底长度;
    // 起点边与终点边相同
    箭头线点组一[0].position = 转换(终点 + 偏移半宽);
    箭头线点组一[1].position = 转换(终点 - 偏移半宽);

    箭头线点组一[2].position = 转换(终点 + 偏移半宽 + 箭头偏移一);
    箭头线点组一[3].position = 转换(终点 - 偏移半宽 + 箭头偏移一);
    for (int 序号 = 0; 序号 < 点个数; 序号++) 箭头线点组一[序号].color = { 颜色 };
    绘制四边形以前两个元素连线为边(元渲染器, 箭头线点组一, 点个数);

    SDL_Vertex 箭头线点组二[点个数]{};
    箭头线点组二[0].position = 转换(终点 + 偏移半宽);
    箭头线点组二[1].position = 转换(终点 - 偏移半宽);
    箭头线点组二[2].position = 转换(终点 + 偏移半宽 + 箭头偏移二);
    箭头线点组二[3].position = 转换(终点 - 偏移半宽 + 箭头偏移二);
    for (int 序号 = 0; 序号 < 点个数; 序号++) 箭头线点组二[序号].color = { 颜色 };
    绘制四边形以前两个元素连线为边(元渲染器, 箭头线点组二, 点个数);
}

void 渲染器::创建(SDL_Window* 窗口)
{
    元渲染器 = SDL_CreateRenderer(窗口, nullptr);
}

void 渲染器::销毁(void)
{
    if (元渲染器 != nullptr) {
        SDL_DestroyRenderer(元渲染器);
        元渲染器 = nullptr;
    }
}

SDL_Renderer* 渲染器::获取(void) const
{
    return 元渲染器;
}