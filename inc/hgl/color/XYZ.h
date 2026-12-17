#pragma once

#include <hgl/math/ClampUtil.h>
#include <cmath>

namespace hgl
{
    // ================= XYZ =================
    constexpr double XYZ_X_R = 0.4124564;
    constexpr double XYZ_X_G = 0.3575761;
    constexpr double XYZ_X_B = 0.1804375;
    constexpr double XYZ_Y_R = 0.2126729;
    constexpr double XYZ_Y_G = 0.7151522;
    constexpr double XYZ_Y_B = 0.0721750;
    constexpr double XYZ_Z_R = 0.0193339;
    constexpr double XYZ_Z_G = 0.1191920;
    constexpr double XYZ_Z_B = 0.9503041;

    template<typename T>
    inline void RGB2XYZ(T &x, T &y, T &z, const T &r, const T &g, const T &b)
    {
        x = XYZ_X_R * r + XYZ_X_G * g + XYZ_X_B * b;
        y = XYZ_Y_R * r + XYZ_Y_G * g + XYZ_Y_B * b;
        z = XYZ_Z_R * r + XYZ_Z_G * g + XYZ_Z_B * b;
    }

    template<typename T>
    inline void XYZ2RGB(T &r, T &g, T &b, const T &x, const T &y, const T &z)
    {
        r =  3.2404542 * x - 1.5371385 * y - 0.4985314 * z;
        g = -0.9692660 * x + 1.8760108 * y + 0.0415560 * z;
        b =  0.0556434 * x - 0.2040259 * y + 1.0572252 * z;
    }

    // XYZ is an unbounded linear-light domain; uint8 overloads were removed.
    // Use the floating-point overloads above with linear RGB/XYZ values.
}
