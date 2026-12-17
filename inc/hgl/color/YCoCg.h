#pragma once

#include<hgl/math/ClampUtil.h>
#include<hgl/color/ColorUtils.h>

namespace hgl
{
    // YCoCg 颜色空间转换系数
    constexpr const double YCOCG_OFFSET = 0.5;

    // RGB -> YCoCg
    // Y  = 0.25*R + 0.5*G + 0.25*B
    // Co = 0.5*R - 0.5*B
    // Cg = -0.25*R + 0.5*G - 0.25*B

    template<typename T>
    inline void RGB2YCoCg(T &y, T &co, T &cg, const T &r, const T &g, const T &b)
    {
        y  = 0.25 * r + 0.5 * g + 0.25 * b;
        co = 0.5 * r - 0.5 * b;
        cg = -0.25 * r + 0.5 * g - 0.25 * b;
    }

    template<typename T>
    inline void YCoCg2RGB(T &r, T &g, T &b, const T &y, const T &co, const T &cg)
    {
        r = y + co - cg;
        g = y + cg;
        b = y - co - cg;
    }

    inline void RGB2YCoCg(uint8 &y, uint8 &co, uint8 &cg, const uint8 &r, const uint8 &g, const uint8 &b)
    {
        const float fr = ColorFromUNorm8(r);
        const float fg = ColorFromUNorm8(g);
        const float fb = ColorFromUNorm8(b);
        y  = ColorUNorm8(0.25f * fr + 0.5f * fg + 0.25f * fb);
        co = ColorUNorm8(0.5f * fr - 0.5f * fb + static_cast<float>(YCOCG_OFFSET));
        cg = ColorUNorm8(-0.25f * fr + 0.5f * fg - 0.25f * fb + static_cast<float>(YCOCG_OFFSET));
    }

    inline void YCoCg2RGB(uint8 &r, uint8 &g, uint8 &b, const uint8 &y, const uint8 &co, const uint8 &cg)
    {
        const float fy = ColorFromUNorm8(y);
        const float co_f = ColorFromUNorm8(co) - static_cast<float>(YCOCG_OFFSET);
        const float cg_f = ColorFromUNorm8(cg) - static_cast<float>(YCOCG_OFFSET);
        r = ColorUNorm8(fy + co_f - cg_f);
        g = ColorUNorm8(fy + cg_f);
        b = ColorUNorm8(fy - co_f - cg_f);
    }

    template<typename T>
    constexpr T RGB2Co(const T &r, const T &b)
    {
        return 0.5 * r - 0.5 * b;
    }

    template<>
    constexpr uint8 RGB2Co(const uint8 &r, const uint8 &b)
    {
        return ColorUNorm8(0.5f * (r / 255.0f) - 0.5f * (b / 255.0f) + static_cast<float>(YCOCG_OFFSET));
    }

    template<typename T>
    constexpr T RGB2Cg(const T &r, const T &g, const T &b)
    {
        return -0.25 * r + 0.5 * g - 0.25 * b;
    }

    template<>
    constexpr uint8 RGB2Cg(const uint8 &r, const uint8 &g, const uint8 &b)
    {
        return ColorUNorm8(-0.25f * (r / 255.0f) + 0.5f * (g / 255.0f) - 0.25f * (b / 255.0f) + static_cast<float>(YCOCG_OFFSET));
    }
}//namespace hgl
