module;

#include <cmath>
#include <cstring>

#include <SDL3/SDL.h>

module 像素组;


void 纹理像素缓冲区::释放元像素组如果需要(void)
{
    if (需要释放 && 元像素组 != nullptr) {
        SDL_Log("[xdbg-内存]释放元像素组指针%p", 元像素组);
        free(元像素组);
    }
    元像素组 = nullptr;
    return;
}

纹理像素缓冲区::纹理像素缓冲区(void)
{
    元像素组 = nullptr;
    纵轴像素个数 = 0;
    横轴像素个数 = 0;
    需要释放 = false;
}

纹理像素缓冲区::纹理像素缓冲区(int 纵像素个数, int 横像素个数)
{
    int 内存大小 = sizeof(Uint32) * 纵像素个数 * 横像素个数;
    元像素组 = (Uint32*)calloc(1, 内存大小);
    if (元像素组 != nullptr) {
        需要释放 = true;
        SDL_Log("[xdbg-内存]创建了基于纵横像素的纹理像素缓冲区，【申请内存】指针%p 内存%d", 元像素组, 内存大小);
    }
    纵轴像素个数 = 纵像素个数;
    横轴像素个数 = 横像素个数;
}

纹理像素缓冲区::纹理像素缓冲区(void* 像素组指针, int 纵像素个数, int 横像素个数) :
    元像素组(static_cast<Uint32*>(像素组指针)),
    纵轴像素个数(纵像素个数),
    横轴像素个数(横像素个数),
    需要释放(false)
{}

纹理像素缓冲区::纹理像素缓冲区(SDL_Texture* 纹理)
{
    void* 像素组指针 = nullptr;
    int 内部行宽 = 0;
    SDL_LockTexture(纹理, nullptr, &像素组指针, &内部行宽);
    
    元像素组 = (static_cast<Uint32*>(像素组指针));
    纵轴像素个数 = 纹理->h;
    横轴像素个数 = 内部行宽 / sizeof(Uint32);
    需要释放 = false;
}

纹理像素缓冲区::~纹理像素缓冲区(void)
{
    释放元像素组如果需要();
    return;
}

纹理像素缓冲区& 纹理像素缓冲区::operator=(const 纹理像素缓冲区& 原缓冲区)
{
    if (this == &原缓冲区) {
        return *this;
    }

    纵轴像素个数 = 原缓冲区.纵轴像素个数;
    横轴像素个数 = 原缓冲区.横轴像素个数;
    需要释放 = 原缓冲区.需要释放;
    释放元像素组如果需要();

    if (原缓冲区.元像素组 == nullptr) {
        return *this;
    }

    int 内存大小 = sizeof(Uint32) * 纵轴像素个数 * 横轴像素个数;
    元像素组 = (Uint32 *)calloc(1, 内存大小);
    if (元像素组 != nullptr) {
        需要释放 = true;
        SDL_Log("[xdbg-内存]赋值将创建新的纹理像素缓冲区，【申请内存】指针%p 内存%d", 元像素组, 内存大小);
        std::memcpy(元像素组, 原缓冲区.元像素组, 内存大小);
    }
    return *this;
}

bool 纹理像素缓冲区::为空(void) const { return 元像素组 == nullptr; }

Uint32* 纹理像素缓冲区::获取元像素组指针(void) const
{
    return 元像素组;
}

Uint32* 纹理像素缓冲区::operator[](int 纵坐标)
{
    return 元像素组 + 纵坐标 * 横轴像素个数;
}

static int 转不超过255的整数(float 比例)
{
    return static_cast<int>(std::rint(比例 * 255.0f));
}

static int 转整数颜色红绿蓝显(float 红, float 绿, float 蓝, float 显)
{
    return 转不超过255的整数(红) << 24 |
        转不超过255的整数(绿) << 16 |
        转不超过255的整数(蓝) << 8 |
        转不超过255的整数(显);
}

void 纹理像素缓冲区::设置红绿蓝显(int 纵坐标, int 横坐标, float 红, float 绿, float 蓝, float 显)
{
    元像素组[纵坐标 * 横轴像素个数 + 横坐标] = 转整数颜色红绿蓝显(红, 绿, 蓝, 显);
}

void 纹理像素缓冲区::设置红绿蓝(int 纵坐标, int 横坐标, float 红, float 绿, float 蓝)
{
    元像素组[纵坐标 * 横轴像素个数 + 横坐标] = 转整数颜色红绿蓝显(红, 绿, 蓝, 1.0);
}

void 纹理像素缓冲区::设置红绿蓝(int 纵坐标, int 横坐标, 三维向量 红绿蓝)
{
    元像素组[纵坐标 * 横轴像素个数 + 横坐标] = 转整数颜色红绿蓝显(红绿蓝[0], 红绿蓝[1], 红绿蓝[2], 1.0);
}

int 纹理像素缓冲区::读取红绿蓝显(int 纵坐标, int 横坐标) const
{
    return 元像素组[纵坐标 * 横轴像素个数 + 横坐标];
}
