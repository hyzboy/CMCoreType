#pragma once

#include <hgl/math/ClampUtil.h>
#include <hgl/color/ColorUtils.h>
#include <hgl/color/Color3f.h>
#include <algorithm>
#include <cmath>

namespace hgl
{
    struct HSLf
    {
        float h = 0.0f; ///< hue in degrees [0, 360)
        float s = 0.0f;
        float l = 0.0f;
    };

    // ================= HSL =================
    template<typename T>
    inline void RGB2HSL(T &h, T &s, T &l, const T &r, const T &g, const T &b)
    {
        T maxc = std::max({r, g, b});
        T minc = std::min({r, g, b});
        l = (maxc + minc) / 2;
        if (maxc == minc) {
            s = 0;
            h = 0;
            return;
        }
        T delta = maxc - minc;
        s = (l > 0.5) ? delta / (2 - maxc - minc) : delta / (maxc + minc);
        if (maxc == r)
            h = (g - b) / delta + (g < b ? 6 : 0);
        else if (maxc == g)
            h = (b - r) / delta + 2;
        else
            h = (r - g) / delta + 4;
        h *= 60;
    }

    template<typename T>
    inline void HSL2RGB(T &r, T &g, T &b, const T &h, const T &s, const T &l)
    {
        if (s == 0) {
            r = g = b = l;
            return;
        }
        auto hue2rgb = [](T p, T q, T t) {
            if (t < static_cast<T>(0)) t += static_cast<T>(1);
            if (t > static_cast<T>(1)) t -= static_cast<T>(1);

            const T one_sixth = static_cast<T>(1.0 / 6.0);
            const T one_half    = static_cast<T>(1.0 / 2.0);
            const T two_thirds  = static_cast<T>(2.0 / 3.0);

            if (t < one_sixth)
                return p + (q - p) * static_cast<T>(6) * t;
            if (t < one_half)
                return q;
            if (t < two_thirds)
                return p + (q - p) * (two_thirds - t) * static_cast<T>(6);

            return p;
        };
        T q = l < 0.5 ? l * (1 + s) : l + s - l * s;
        T p = 2 * l - q;
        T hk = h / static_cast<T>(360);
        hk -= std::floor(hk);
        r = hue2rgb(p, q, hk + 1.0/3);
        g = hue2rgb(p, q, hk);
        b = hue2rgb(p, q, hk - 1.0/3);
    }

    inline HSLf RGB2HSL(const Color3f &rgb)
    {
        HSLf out;
        RGB2HSL(out.h, out.s, out.l, rgb.r, rgb.g, rgb.b);
        return out;
    }

    inline Color3f HSL2RGB(const HSLf &hsl)
    {
        float r = 0.0f, g = 0.0f, b = 0.0f;
        HSL2RGB(r, g, b, hsl.h, hsl.s, hsl.l);
        return Color3f(r, g, b);
    }

    // uint8 特化：H 用 0..255 映射到 0..360 度，S/L 用 0..255 映射到 0..1
    inline void RGB2HSL(uint8 &h, uint8 &s, uint8 &l, const uint8 &r, const uint8 &g, const uint8 &b)
    {
        float fh = 0.0f, fs = 0.0f, fl = 0.0f;
        RGB2HSL(fh, fs, fl, ColorFromUNorm8(r), ColorFromUNorm8(g), ColorFromUNorm8(b));
        h = ColorRoundByte(fh / 360.0f * 255.0f);
        s = ColorRoundByte(fs * 255.0f);
        l = ColorRoundByte(fl * 255.0f);
    }

    inline void HSL2RGB(uint8 &r, uint8 &g, uint8 &b, const uint8 &h, const uint8 &s, const uint8 &l)
    {
        float fr = 0.0f, fg = 0.0f, fb = 0.0f;
        HSL2RGB(fr, fg, fb, ColorFromUNorm8(h) * 360.0f, ColorFromUNorm8(s), ColorFromUNorm8(l));
        r = ColorUNorm8(fr);
        g = ColorUNorm8(fg);
        b = ColorUNorm8(fb);
    }
}
