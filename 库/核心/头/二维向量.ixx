module;

#include <string>

#include <SDL3/SDL.h>

export module 二维向量;

export class 二维向量 {
    private:
        float 分量[2];
    public:

        二维向量();
        二维向量(float 分量一, float 分量二);

        二维向量 operator-() const;
        float operator[](int 序号) const;
        float& operator[](int 序号);

        二维向量& operator+=(const 二维向量& 加向量);
        二维向量& operator-=(const 二维向量& 加向量);
        二维向量& operator*=(float 标量);
        二维向量& operator/=(float 标量);

        float 平方和(void) const;
        float 长度(void) const;

        std::string 转字符串(void) const;

};

// 四则运算默认不操作参数
export 二维向量 operator+(const 二维向量& 向量一, const 二维向量& 向量二);
export 二维向量 operator-(const 二维向量& 向量一, const 二维向量& 向量二);
export 二维向量 operator*(float 标量, const 二维向量& 向量);
export 二维向量 operator*(const 二维向量& 向量, float 标量);
export 二维向量 operator/(const 二维向量& 向量, float 标量);

export float 点乘(const 二维向量& 向量一, const 二维向量& 向量二);
export 二维向量 叉乘(const 二维向量& 向量一, const 二维向量& 向量二);
export 二维向量 归一化(const 二维向量& 向量);

export SDL_FPoint 转换(二维向量 向量);