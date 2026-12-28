module;

#include <cmath>
#include <string>
#include <sstream>
#include <format>

module 三维向量;

三维向量::三维向量(): 分量{0,0,0} {}
三维向量::三维向量(float 分量一, float 分量二, float 分量三): 分量{分量一, 分量二, 分量三} {}

三维向量 三维向量::operator-() const
{
    return 三维向量(-分量[0], -分量[1], -分量[2]);
}

float 三维向量::operator[](int 序号) const
{
    return 分量[序号];
}

float& 三维向量::operator[](int 序号) 
{
    return 分量[序号];
}

三维向量& 三维向量::operator+=(const 三维向量& 加向量)
{
    for (int 序号 = 0; 序号 < 3; 序号++) {
        分量[序号] += 加向量[序号];
    }
    return *this;
}

三维向量& 三维向量::operator-=(const 三维向量& 加向量)
{
    for (int 序号 = 0; 序号 < 3; 序号++) {
        分量[序号] -= 加向量[序号];
    }
    return *this;
}

三维向量& 三维向量::operator*=(float 标量)
{
    for (int 序号 = 0; 序号 < 3; 序号++) {
        分量[序号] *= 标量;
    }
    return *this;
}

三维向量& 三维向量::operator/=(float 标量)
{
    return (*this) *= (1/标量);
}

float 三维向量::平方和(void) const
{
    float 和 = 0;
    for (int 序号 = 0; 序号 < 3; 序号++) {
        和 += 分量[序号] * 分量[序号];
    }
    return 和;
}

float 三维向量::长度(void) const
{
    return std::sqrt(平方和());
}

std::string 三维向量::转字符串(void) const
{
    std::ostringstream 输出流;
    输出流 << "(" << 分量[0] << "," << 分量[1] << "," << 分量[2]  << ")";
    return 输出流.str();
}

三维向量 operator+(const 三维向量& 向量一, const 三维向量& 向量二)
{
    return 三维向量(
        向量一[0] + 向量二[0],
        向量一[1] + 向量二[1],
        向量一[2] + 向量二[2]
    );
}

三维向量 operator-(const 三维向量& 向量一, const 三维向量& 向量二)
{
    return 三维向量(
        向量一[0] - 向量二[0],
        向量一[1] - 向量二[1],
        向量一[2] - 向量二[2]
    );
}

三维向量 operator*(float 标量, const 三维向量& 向量)
{
    return 三维向量(
        标量 * 向量[0],
        标量 * 向量[1],
        标量 * 向量[2]
    );
}

三维向量 operator*(const 三维向量& 向量, float 标量)
{
    return 标量 * 向量;
}

三维向量 operator/(const 三维向量& 向量, float 标量)
{
    return 三维向量(
        向量[0] / 标量,
        向量[1] / 标量,
        向量[2] / 标量
    );
}

float 点乘(const 三维向量& 向量一, const 三维向量& 向量二)
{
    float 和 = 0;
    for (int 序号 = 0; 序号 < 3; 序号++) {
        和 += 向量一[序号] * 向量二[序号];
    }
    return 和;
}

三维向量 叉乘(const 三维向量& 向量一, const 三维向量& 向量二)
{
    三维向量 结果 = {};
    结果[0] = 向量一[1] * 向量二[2] - 向量一[2] * 向量二[1];
    结果[1] = 向量一[2] * 向量二[0] - 向量一[0] * 向量二[2];
    结果[2] = 向量一[0] * 向量二[1] - 向量一[1] * 向量二[0];
    return 结果;
}

三维向量 归一化(const 三维向量& 向量)
{
    float 长度 = 向量.长度();
    if (长度 == 0.0) {
        return 三维向量(0, 0, 0);
    }
    return 三维向量(
        向量[0] / 长度,
        向量[1] / 长度,
        向量[2] / 长度
    );
}