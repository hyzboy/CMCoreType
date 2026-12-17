#pragma once

#include<hgl/color/Color3f.h>
#include<hgl/color/Color4f.h>

namespace hgl
{
    /// Maximum absolute channel difference (L-infinity metric, not perceptual deltaE).
    /// Components are compared directly since Color3f subtraction clamps negative results.
    inline float ColorMaxChannelDelta(const Color3f &a,const Color3f &b) noexcept
    {
        const float dr = a.r > b.r ? a.r - b.r : b.r - a.r;
        const float dg = a.g > b.g ? a.g - b.g : b.g - a.g;
        const float db = a.b > b.b ? a.b - b.b : b.b - a.b;
        float result = dr > dg ? dr : dg;
        return result > db ? result : db;
    }

    inline float ColorMaxChannelDelta(const Color4f &a,const Color4f &b) noexcept
    {
        const float dr = a.r > b.r ? a.r - b.r : b.r - a.r;
        const float dg = a.g > b.g ? a.g - b.g : b.g - a.g;
        const float db = a.b > b.b ? a.b - b.b : b.b - a.b;
        const float da = a.a > b.a ? a.a - b.a : b.a - a.a;
        float result = dr > dg ? dr : dg;
        if(db > result) result = db;
        return da > result ? da : result;
    }
}
