#include<hgl/color/LinearColor4f.h>
#include<hgl/color/Color4f.h>
#include<hgl/color/sRGBConvert.h>
#include<hgl/math/FloatPrecision.h>
namespace hgl
{

    //--------------------------------------------------------------------------------------------------
    LinearColor4f::LinearColor4f(const Color4f &v)
    {
        r = sRGB2Linear(v.r);
        g = sRGB2Linear(v.g);
        b = sRGB2Linear(v.b);
        a = v.a;  // Alpha不参与色彩空间转换
    }

    //--------------------------------------------------------------------------------------------------
    void LinearColor4f::clamp()
    {
        // RGB is unbounded for HDR; alpha always remains normalized.
        a=ColorClamp01(a);
    }

    //--------------------------------------------------------------------------------------------------
    void LinearColor4f::lerp(float nr, float ng, float nb, float t)
    {
        if(t<=0)return;
        if(t>=1)
        {
            r=nr;
            g=ng;
            b=nb;
            return;
        }

        r+=(nr-r)*t;
        g+=(ng-g)*t;
        b+=(nb-b)*t;
    }

    //--------------------------------------------------------------------------------------------------
    Color4f LinearColor4f::toSRGB() const
    {
        return Color4f(Linear2sRGB(r),Linear2sRGB(g),Linear2sRGB(b),a);
    }

    //--------------------------------------------------------------------------------------------------
    const LinearColor4f &LinearColor4f::operator = (const Color4f &v)
    {
        r = sRGB2Linear(v.r);
        g = sRGB2Linear(v.g);
        b = sRGB2Linear(v.b);
        a = ColorClamp01(v.a);
        return *this;
    }

    //--------------------------------------------------------------------------------------------------
    bool LinearColor4f::operator == (const LinearColor4f &v) const
    {
        if(!math::IsNearlyEqual(r,v.r))return(false);
        if(!math::IsNearlyEqual(g,v.g))return(false);
        if(!math::IsNearlyEqual(b,v.b))return(false);
        if(!math::IsNearlyEqual(a,v.a))return(false);
        return(true);
    }

    //--------------------------------------------------------------------------------------------------
    bool LinearColor4f::operator != (const LinearColor4f &v) const
    {
        if(!math::IsNearlyEqual(r,v.r))return(true);
        if(!math::IsNearlyEqual(g,v.g))return(true);
        if(!math::IsNearlyEqual(b,v.b))return(true);
        if(!math::IsNearlyEqual(a,v.a))return(true);
        return(false);
    }

    //--------------------------------------------------------------------------------------------------
}

namespace hgl
{
    const LinearColor4f LinearBlackColor4f(0,0,0,1);
    const LinearColor4f LinearWhiteColor4f(1,1,1,1);
    const LinearColor4f LinearRedColor4f(1,0,0,1);
    const LinearColor4f LinearGreenColor4f(0,1,0,1);
    const LinearColor4f LinearBlueColor4f(0,0,1,1);
    const LinearColor4f LinearYellowColor4f(1,1,0,1);
}
