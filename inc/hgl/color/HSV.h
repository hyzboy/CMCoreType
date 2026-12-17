#pragma once

#include <hgl/math/ClampUtil.h>
#include <hgl/color/ColorUtils.h>
#include <hgl/color/Color3f.h>
#include <algorithm>
#include <cmath>

namespace hgl
{
    struct HSVf
    {
        float h = 0.0f; ///< hue in degrees [0, 360)
        float s = 0.0f;
        float v = 0.0f;
    };

    // ================= HSV =================
    template<typename T>
    inline void RGB2HSV(T &h, T &s, T &v, const T &r, const T &g, const T &b)
    {
        T maxc = std::max({r, g, b});
        T minc = std::min({r, g, b});
        v = maxc;
        T delta = maxc - minc;
        if (maxc == 0) {
            s = 0;
            h = 0;
            return;
        }
        s = delta / maxc;
        if (delta == 0) {
            h = 0;
        } else if (maxc == r) {
            h = (g - b) / delta;
        } else if (maxc == g) {
            h = 2 + (b - r) / delta;
        } else {
            h = 4 + (r - g) / delta;
        }
        h *= 60;
        if (h < 0) h += 360;
    }

    template<typename T>
    inline void HSV2RGB(T &r, T &g, T &b, const T &h, const T &s, const T &v)
    {
        if (s == 0) {
            r = g = b = v;
            return;
        }
        T hh = h;
        if (hh < static_cast<T>(0) || hh >= static_cast<T>(360))
        {
            hh = std::fmod(hh, static_cast<T>(360));
            if (hh < static_cast<T>(0))
                hh += static_cast<T>(360);
        }
        hh /= 60;
        int i = int(hh);
        T ff = hh - i;
        T p = v * (1 - s);
        T q = v * (1 - s * ff);
        T t = v * (1 - s * (1 - ff));
        switch (i) {
            case 0: r = v; g = t; b = p; break;
            case 1: r = q; g = v; b = p; break;
            case 2: r = p; g = v; b = t; break;
            case 3: r = p; g = q; b = v; break;
            case 4: r = t; g = p; b = v; break;
            default: r = v; g = p; b = q; break;
        }
    }

    inline HSVf RGB2HSV(const Color3f &rgb)
    {
        HSVf out;
        RGB2HSV(out.h, out.s, out.v, rgb.r, rgb.g, rgb.b);
        return out;
    }

    inline Color3f HSV2RGB(const HSVf &hsv)
    {
        float r = 0.0f, g = 0.0f, b = 0.0f;
        HSV2RGB(r, g, b, hsv.h, hsv.s, hsv.v);
        return Color3f(r, g, b);
    }

    // uint8 特化：H 用 0..255 映射到 0..360 度，S/V 用 0..255 映射到 0..1
    inline void RGB2HSV(uint8 &h, uint8 &s, uint8 &v, const uint8 &r, const uint8 &g, const uint8 &b)
    {
        float fh = 0.0f, fs = 0.0f, fv = 0.0f;
        RGB2HSV(fh, fs, fv, ColorFromUNorm8(r), ColorFromUNorm8(g), ColorFromUNorm8(b));
        h = ColorRoundByte(fh / 360.0f * 255.0f);
        s = ColorRoundByte(fs * 255.0f);
        v = ColorRoundByte(fv * 255.0f);
    }

    inline void HSV2RGB(uint8 &r, uint8 &g, uint8 &b, const uint8 &h, const uint8 &s, const uint8 &v)
    {
        float fr = 0.0f, fg = 0.0f, fb = 0.0f;
        HSV2RGB(fr, fg, fb, ColorFromUNorm8(h) * 360.0f, ColorFromUNorm8(s), ColorFromUNorm8(v));
        r = ColorUNorm8(fr);
        g = ColorUNorm8(fg);
        b = ColorUNorm8(fb);
    }
}
