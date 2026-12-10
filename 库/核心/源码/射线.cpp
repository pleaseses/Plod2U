#include "射线.h"

射线::射线(const 三维向量& 起点向量, const 三维向量& 方向向量): 起点(起点向量), 方向(方向向量) {}

const 三维向量& 射线::获取起点() const
{
    return 起点;
}

const 三维向量& 射线::获取方向() const
{
    return 方向;
}

三维向量 射线::求已走(double 时刻) const
{
    return 起点 + 时刻 * 方向;
}
