module;

#include <SDL3/SDL.h>

module 画布;

渲染点::渲染点(SDL_Event* 事件指针)
{
    坐标 = 二维向量{ 事件指针->button.x, 事件指针->button.y };
}

const 二维向量& 渲染点::获取坐标(void) const
{
    return 坐标;
}

std::string 渲染点::转字符串(void) const
{
    std::ostringstream 输出流{};
    输出流 << "坐标" << 坐标.转字符串() << " ";
    return 输出流.str();
}

void 笔划::添一点(渲染点 新点)
{
    点组.push_back(新点);
}

const std::vector<渲染点>& 笔划::获取点组(void) const
{
    return 点组;
}

const size_t 笔划::获取点个数(void) const
{
    return 点组.size();
}

const 二维向量& 笔划::获取点坐标(size_t 序号) const
{
    return 点组[序号].获取坐标();
}

std::string 笔划::转字符串(void) const
{
    std::ostringstream 输出流;
    for (渲染点 点 : 点组) 输出流 << 点.转字符串();
    return 输出流.str();
}

void 画布::打印活跃笔划(void) const
{
    std::cout << 活跃笔划.转字符串() << std::endl;
}
