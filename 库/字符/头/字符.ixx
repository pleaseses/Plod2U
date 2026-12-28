module;

#include <string>
#include <unordered_map>

#include <SDL3/SDL.h>

export module 字符;

export struct 字符拓扑
{
    public:
        SDL_Vertex* 顶点组;
        int 顶点个数;
        int* 索引组;
        int 索引个数;
};

export std::unordered_map<Uint32, 字符拓扑> 字符映射库;

export void 打印字符串对应的UTF8(std::string 字符串);