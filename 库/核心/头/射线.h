#include "三维向量.h"

class 射线 {
    private:
        三维向量 起点;
        三维向量 方向;

    public:
        射线();
        射线(const 三维向量& 起点, const 三维向量&方向);

        const 三维向量& 获取起点() const;
        const 三维向量& 获取方向() const;

        三维向量 求已走(double 时刻) const;
};