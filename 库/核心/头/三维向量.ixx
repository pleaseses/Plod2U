module;

#include <string>

export module 三维向量;

export class 三维向量 {
    public:
        double 分量[3];

        三维向量();
        三维向量(double 分量一, double 分量二, double 分量三);

        三维向量 operator-() const;
        double operator[](int 序号) const;
        double& operator[](int 序号);

        三维向量& operator+=(const 三维向量& 加向量);
        三维向量& operator-=(const 三维向量& 加向量);
        三维向量& operator*=(double 标量);
        三维向量& operator/=(double 标量);

        double 平方和(void) const;
        double 长度(void) const;

        std::string 转字符串(void) const;
};

// 四则运算默认不操作参数
export 三维向量 operator+(const 三维向量& 向量一, const 三维向量& 向量二);
export 三维向量 operator-(const 三维向量& 向量一, const 三维向量& 向量二);
export 三维向量 operator*(double 标量, const 三维向量& 向量);
export 三维向量 operator*(const 三维向量& 向量, double 标量);
export 三维向量 operator/(const 三维向量& 向量, double 标量);

export double 点乘(const 三维向量& 向量一, const 三维向量& 向量二);
export 三维向量 叉乘(const 三维向量& 向量一, const 三维向量& 向量二);
export 三维向量 归一化(const 三维向量& 向量);
