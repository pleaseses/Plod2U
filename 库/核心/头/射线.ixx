export module 射线;

import 三维向量;

export class 射线 {
    public:
        三维向量 起点;
        三维向量 方向;

        射线();
        射线(const 三维向量& 起点, const 三维向量&方向);

        const 三维向量& 获取起点() const;
        const 三维向量& 获取方向() const;

        三维向量 求已走(double 时刻) const;
};