module;

#include <string>
#include <unordered_map>

#include <SDL3/SDL.h>

module 字符;

字符拓扑 拓扑x {
    .顶点组 = {
        {}
    },
    .顶点个数 = 0,
    .索引组 = {},
    .索引个数 = 0
};

std::unordered_map<Uint32, 字符拓扑> 字符映射库 = {
    { U'x', 拓扑x },
    { U'y', 拓扑x },
};

void 打印字符串对应的UTF8(std::string 字符串)
{
    const char* 当前字符 = 字符串.c_str();
    size_t 剩余字符长度 = 字符串.size();
    Uint32 当前UTF8 = 0;

    while (剩余字符长度 > 0) {
        当前UTF8 = SDL_StepUTF8(&当前字符, &剩余字符长度);
        SDL_Log("当前UTF8 %d", 当前UTF8);
    }
}
