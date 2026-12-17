#pragma once

#include<hgl/platform/Platform.h>

namespace hgl
{
    /// Finite-safe clamp to the normalized [0,1] range. NaN maps to zero.
    constexpr float ColorClamp01(const float value) noexcept
    {
        if(!(value > 0.0f))
            return 0.0f;
        if(value > 1.0f)
            return 1.0f;
        return value;
    }

    /// Convert a normalized component to UNORM8 with saturation and round-to-nearest.
    constexpr uint8 ColorUNorm8(const float value) noexcept
    {
        if(!(value > 0.0f))
            return 0;
        if(value >= 1.0f)
            return 255;
        return static_cast<uint8>(value * 255.0f + 0.5f);
    }

    /// Saturate and round a 0..255 valued component.
    constexpr uint8 ColorRoundByte(const float value) noexcept
    {
        if(!(value > 0.0f))
            return 0;
        if(value >= 255.0f)
            return 255;
        return static_cast<uint8>(value + 0.5f);
    }

    constexpr float ColorFromUNorm8(const uint8 value) noexcept
    {
        return static_cast<float>(value) / 255.0f;
    }

    /// Saturating byte arithmetic used by unsigned 8-bit color types.
    inline uint8 ColorAddU8(const uint8 a, const int b) noexcept
    {
        const int value = static_cast<int>(a) + b;
        if(value <= 0)
            return 0;
        if(value >= 255)
            return 255;
        return static_cast<uint8>(value);
    }

    inline uint8 ColorMulU8(const uint8 a, const uint8 b) noexcept
    {
        const int value = static_cast<int>(a) * static_cast<int>(b);
        if(value >= 255)
            return 255;
        return static_cast<uint8>(value);
    }

    inline uint8 ColorDivideU8(const uint8 a, const uint8 b) noexcept
    {
        if(b == 0)
            return 255;
        const int value = static_cast<int>(a) / static_cast<int>(b);
        if(value >= 255)
            return 255;
        return static_cast<uint8>(value);
    }

    inline uint8 ColorScaleU8(const uint8 value, const float factor) noexcept
    {
        if(!(factor > 0.0f))
            return 0;
        return ColorUNorm8(ColorFromUNorm8(value) * factor);
    }

    inline uint8 ColorDivideU8Float(const uint8 value, const float divisor) noexcept
    {
        if(divisor == 0.0f)
            return 255;
        if(!(divisor > 0.0f))
            return 0;
        return ColorUNorm8(ColorFromUNorm8(value) / divisor);
    }
}

