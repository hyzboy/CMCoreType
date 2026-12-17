#pragma once

#include<hgl/color/Color4f.h>
#include<hgl/color/ColorUtils.h>

namespace hgl
{
    /// Raw normalized UNORM decode; no transfer function or gamut conversion is applied.
    inline Color4f DecodeUNormRGBA8(const uint8 *rgba)
    {
        if(!rgba)
            return Color4f(0,0,0,0);
        return Color4f(ColorFromUNorm8(rgba[0]),ColorFromUNorm8(rgba[1]),ColorFromUNorm8(rgba[2]),ColorFromUNorm8(rgba[3]));
    }

    inline Color4f DecodeUNormBGRA8(const uint8 *bgra)
    {
        if(!bgra)
            return Color4f(0,0,0,0);
        return Color4f(ColorFromUNorm8(bgra[2]),ColorFromUNorm8(bgra[1]),ColorFromUNorm8(bgra[0]),ColorFromUNorm8(bgra[3]));
    }

    /// Unpack A2 in bits 31..30, followed by 10-bit B, G, R from high to low.
    inline Color4f DecodeUNormA2B10G10R10(const uint32 packed)
    {
        const float r=float(packed & 1023u) / 1023.0f;
        const float g=float((packed >> 10) & 1023u) / 1023.0f;
        const float b=float((packed >> 20) & 1023u) / 1023.0f;
        const float a=float((packed >> 30) & 3u) / 3.0f;
        return Color4f(r,g,b,a);
    }

    /// Unpack A2 in bits 31..30, followed by 10-bit R, G, B from high to low.
    inline Color4f DecodeUNormA2R10G10B10(const uint32 packed)
    {
        const float r=float((packed >> 20) & 1023u) / 1023.0f;
        const float g=float((packed >> 10) & 1023u) / 1023.0f;
        const float b=float(packed & 1023u) / 1023.0f;
        const float a=float((packed >> 30) & 3u) / 3.0f;
        return Color4f(r,g,b,a);
    }
}
