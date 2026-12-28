module;

#include <SDL3/SDL.h>

export module 画布;

#ifdef __INTELLISENSE__
#include <string>
#include <vector>
#include <iostream>
#else
import std;
#endif

import 二维向量;

export class 渲染点
{
private:
    二维向量 坐标;

public:
    渲染点(SDL_Event* 事件指针);
    const 二维向量& 获取坐标(void) const;
    std::string 转字符串(void) const;
};

export class 笔划
{
private:
    std::vector<渲染点> 点组;

public:
    void 添一点(渲染点 新点);

    const std::vector<渲染点>& 获取点组(void) const;
    const size_t 获取点个数(void) const;
    const 二维向量& 获取点坐标(size_t 序号) const;
    std::string 转字符串(void) const;
};

export class 画布 {
public:
    笔划 活跃笔划;
    std::vector<笔划> 历史笔划组;

    void 打印活跃笔划(void) const;

};