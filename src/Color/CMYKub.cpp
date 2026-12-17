#include<hgl/color/CMYKub.h>
#include<hgl/color/CMYKf.h>
namespace hgl
{
    //--------------------------------------------------------------------------------------------------
    void CMYKub::clamp()
    {
        // uint8 values are naturally clamped to 0-255 by type
    }

    //--------------------------------------------------------------------------------------------------
    CMYKub::CMYKub(const CMYKf &v)
    {
        x = ColorUNorm8(v.x);
        y = ColorUNorm8(v.y);
        z = ColorUNorm8(v.z);
        w = ColorUNorm8(v.w);
        clamp();
    }

    //--------------------------------------------------------------------------------------------------
    void CMYKub::setf(float fc, float fm, float fy, float fk)
    {
        x = ColorUNorm8(fc);
        y = ColorUNorm8(fm);
        z = ColorUNorm8(fy);
        w = ColorUNorm8(fk);
        clamp();
    }

    //--------------------------------------------------------------------------------------------------
    CMYKf CMYKub::toCMYKf() const
    {
        return CMYKf(ColorFromUNorm8(x), ColorFromUNorm8(y), ColorFromUNorm8(z), ColorFromUNorm8(w));
    }

    //--------------------------------------------------------------------------------------------------
    const CMYKub &CMYKub::operator=(const CMYKf &v)
    {
        x = ColorUNorm8(v.x);
        y = ColorUNorm8(v.y);
        z = ColorUNorm8(v.z);
        w = ColorUNorm8(v.w);
        clamp();
        return *this;
    }

    //--------------------------------------------------------------------------------------------------
    bool CMYKub::operator==(const CMYKub &v) const
    {
        if(x != v.x)return(false);
        if(y != v.y)return(false);
        if(z != v.z)return(false);
        if(w != v.w)return(false);

        return(true);
    }

    //--------------------------------------------------------------------------------------------------
    bool CMYKub::operator!=(const CMYKub &v) const
    {
        if(x != v.x)return(true);
        if(y != v.y)return(true);
        if(z != v.z)return(true);
        if(w != v.w)return(true);

        return(false);
    }

    //--------------------------------------------------------------------------------------------------
}

namespace hgl
{
    const CMYKub WhiteCMYKub(0, 0, 0, 0);       // No ink
    const CMYKub BlackCMYKub(0, 0, 0, 255);     // Pure black
    const CMYKub CyanCMYKub(255, 0, 0, 0);
    const CMYKub MagentaCMYKub(0, 255, 0, 0);
    const CMYKub YellowCMYKub(0, 0, 255, 0);
    const CMYKub RedCMYKub(0, 255, 255, 0);     // M + Y
    const CMYKub GreenCMYKub(255, 0, 255, 0);   // C + Y
    const CMYKub BlueCMYKub(255, 255, 0, 0);    // C + M
}
