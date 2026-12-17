/** Color core regression tests: numeric types, color-space conversions, packing and decoding. */

#include <hgl/color/Color.h>
#include <hgl/color/Color3f.h>
#include <hgl/color/Color3ub.h>
#include <hgl/color/Color4f.h>
#include <hgl/color/Color4ub.h>
#include <hgl/color/CMYKf.h>
#include <hgl/color/CMYKub.h>
#include <hgl/color/HSL.h>
#include <hgl/color/HSV.h>
#include <hgl/color/YCbCr.h>
#include <hgl/color/YCoCg.h>
#include <hgl/color/XYZ.h>
#include <hgl/color/OKLab.h>
#include <hgl/color/LinearColor3f.h>
#include <hgl/color/LinearColor4f.h>
#include <hgl/color/sRGBConvert.h>
#include <hgl/color/ColorDecode.h>
#include <hgl/color/ColorDifference.h>
#include <hgl/color/ColorFormat.h>
#include <hgl/color/ColorLerp.h>
#include <hgl/color/ColorPacking.h>
#include <hgl/log/Log.h>
#include <hgl/log/Logger.h>
#include <cmath>
#include <limits>
#include <cstdint>

using namespace hgl;

namespace
{
    int checks = 0;
    int failed = 0;

    bool Check(bool ok, const char *what)
    {
        ++checks;
        if (!ok)
        {
            ++failed;
            GLogError(u8"[FAIL] %s", what);
        }
        return ok;
    }

    bool Near(float a, float b, float eps = 1e-4f)
    {
        return std::fabs(a - b) <= eps;
    }

    bool NearV(const Color3f &a, const Color3f &b, float eps = 1e-4f)
    {
        return Near(a.r, b.r, eps) && Near(a.g, b.g, eps) && Near(a.b, b.b, eps);
    }

    void TestCoreTypes()
    {
        Check(ColorUNorm8(0.5f) == 128 && ColorUNorm8(1.0f) == 255 && ColorUNorm8(-3.0f) == 0, "TC-1 UNORM8 round and clamp");
        Check(ColorUNorm8(std::numeric_limits<float>::quiet_NaN()) == 0, "TC-1 UNORM8 NaN maps to zero");
        Check(Color3f(0.5f, 0.25f, 0.75f).toColor3ub() == Color3ub(128, 64, 191), "TC-1 float to byte rounds half up");
        Check(Color3ub(128, 64, 191).toColor3f().toColor3ub() == Color3ub(128, 64, 191), "TC-1 byte roundtrip");
        Check(Color3ub(Color3f(2.0f, -1.0f, 0.0f)) == Color3ub(255, 0, 0), "TC-1 float to byte saturates");
        Color3ub unsafe;
        unsafe.setf(-1.0f, 2.0f, std::numeric_limits<float>::quiet_NaN());
        Check(unsafe == Color3ub(0, 255, 0), "TC-1 setf rejects out of range and NaN");

        Color3ub add(250, 5, 1);
        add += Color3ub(10, 10, 254);
        Check(add == Color3ub(255, 15, 255), "TC-1 Color3ub += saturates");
        Color3ub sub(5, 0, 1);
        sub -= Color3ub(10, 10, 1);
        Check(sub == Color3ub(0, 0, 0), "TC-1 Color3ub -= saturates");
        Check(Color3ub(200, 128, 10) * Color3ub(2, 2, 2) == Color3ub(255, 255, 20), "TC-1 Color3ub *= saturates");
        Check(Color4ub(128, 0, 255, 100).toColor4f().toColor4ub() == Color4ub(128, 0, 255, 100), "TC-1 Color4ub roundtrip");

        Color4ub add4(250, 0, 100, 255);
        add4 += Color4ub(10, 10, 155, 10);
        Check(add4 == Color4ub(255, 10, 255, 255), "TC-1 Color4ub += saturates");
        Check(Color4ub(10, 20, 30, 40) / Color4ub(0, 2, 0, 4) == Color4ub(255, 10, 255, 10), "TC-1 Color4ub division is deterministic");
        Check(0.5f * Color3ub(255, 1, 200) == Color3ub(128, 1, 100), "TC-1 float lhs Color3ub multiply rounds");
        Check(200.0f / Color3ub(100, 0, 4) == Color3ub(2, 255, 50), "TC-1 float lhs Color3ub division saturates");
        Check(0.5f * Color4ub(255, 2, 200, 2) == Color4ub(128, 1, 100, 1), "TC-1 float lhs Color4ub multiply rounds");
        Color4f fade(0.0f, 0.0f, 0.0f, 0.25f);
        fade.lerp(Color4f(1.0f, 1.0f, 1.0f, 0.75f), 1.0f);
        Check(Near(fade.a, 0.75f), "TC-1 Color4f lerp alpha at t=1");
        fade.lerp(Color4f(0.0f, 0.0f, 0.0f, 0.25f), 0.5f);
        Check(Near(fade.a, 0.5f) && Near(fade.r, 0.5f), "TC-1 Color4f lerp interpolates RGBA");
        Color4ub fade8(255, 255, 255, 64);
        fade8.lerp(Color4ub(0, 0, 0, 192), 0.5f);
        Check(Near(fade8.w / 255.0f, 0.5019608f, 0.002f) && fade8.x == 128, "TC-1 Color4ub lerp interpolates alpha");

        Color3ub half_a(0, 0, 0), half_b(255, 255, 255);
        Check(ColorLerp(half_a, half_b, 0.5f) == Color3ub(128, 128, 128), "TC-1 free ColorLerp rounds bytes");
        Check(ColorLerp(Color3f(1, 0, 0), Color3f(0, 0, 1), 0.5f) == Color3f(0.5f, 0, 0.5f), "TC-1 free ColorLerp float works without clamping differences");

        CMYKf cmyk(Color3f(1.0f, 0.5f, 0.0f));
        Check(NearV(cmyk.toRGB(), Color3f(1.0f, 0.5f, 0.0f), 1e-4f), "TC-1 CMYK roundtrip");
        CMYKub cmyk8(250, 0, 0, 255);
        cmyk8 += CMYKub(10, 0, 0, 0);
        Check(cmyk8.x == 255 && cmyk8.w == 255, "TC-1 CMYKub saturates");

        LinearColor4f lin(Color3f(0.5f, 0.5f, 0.5f), 1.0f);
        lin.w = 2.0f;
        lin.set(0.25f, 0.25f, 0.25f, 3.0f);
        Check(lin.w == 1.0f, "TC-1 LinearColor4f clamps alpha");
        Check(Near(lin.toSRGB().r, 0.5370988f, 0.002f), "TC-1 LinearColor4f toSRGB clamps into Color4f range");
        LinearColor3f hdr(4.0f, 2.0f, 0.5f);
        Check(hdr.r == 4.0f && Near(hdr.toSRGB().r, 1.0f) && Near(hdr.toSRGB().g, 1.0f), "TC-1 linear HDR stores >1 while LDR output is clamped");
        const Color3f nan_color(std::numeric_limits<float>::quiet_NaN(), 0.5f, 1.0f);
        Check(nan_color.r == 0.0f && nan_color.b == 1.0f, "TC-1 Color3f clamps NaN to zero");
    }

    void TestColorSpaces()
    {
        HSLf hsl = RGB2HSL(Color3f(0.0f, 1.0f, 0.0f));
        Check(Near(hsl.h, 120.0f, 0.01f) && Near(hsl.s, 1.0f) && Near(hsl.l, 0.5f), "TC-2 HSL green hue");
        Check(NearV(HSL2RGB(hsl), Color3f(0, 1, 0), 1e-4f), "TC-2 HSL float roundtrip");
        uint8 h8 = 0, s8 = 0, l8 = 0;
        RGB2HSL(h8, s8, l8, uint8(0), uint8(255), uint8(0));
        Check(h8 > 80 && h8 < 90 && s8 == 255 && l8 == 128, "TC-2 HSL uint8 uses byte range");
        uint8 r8 = 0, g8 = 0, b8 = 0;
        HSL2RGB(r8, g8, b8, h8, s8, l8);
        Check(g8 > 250 && r8 < 5 && b8 < 5, "TC-2 HSL uint8 roundtrip");

        HSVf hsv = RGB2HSV(Color3f(0.0f, 0.0f, 1.0f));
        Check(Near(hsv.h, 240.0f, 0.01f) && Near(hsv.s, 1.0f) && Near(hsv.v, 1.0f), "TC-2 HSV blue");
        Check(NearV(HSV2RGB(hsv), Color3f(0, 0, 1), 1e-4f), "TC-2 HSV float roundtrip");
        Check(NearV(HSV2RGB(HSVf{-30.0f, 1.0f, 1.0f}), Color3f(1.0f, 0.0f, 0.5f), 1e-4f), "TC-2 HSV negative hue wraps");
        Check(NearV(HSV2RGB(HSVf{390.0f, 1.0f, 1.0f}), Color3f(1.0f, 0.5f, 0.0f), 1e-4f), "TC-2 HSV hue above 360 wraps");
        Check(NearV(HSL2RGB(HSLf{-30.0f, 1.0f, 0.5f}), Color3f(1.0f, 0.0f, 0.5f), 1e-4f), "TC-2 HSL negative hue wraps");
        Check(NearV(HSL2RGB(HSLf{390.0f, 1.0f, 0.5f}), Color3f(1.0f, 0.5f, 0.0f), 1e-4f), "TC-2 HSL hue above 360 wraps");
        RGB2HSV(h8, s8, l8, uint8(0), uint8(255), uint8(0));
        Check(h8 > 80 && h8 < 90 && s8 == 255 && l8 == 255, "TC-2 HSV uint8 uses byte range");

        uint8 y8 = 0, cb8 = 0, cr8 = 0;
        RGB2YCbCr(y8, cb8, cr8, uint8(255), uint8(255), uint8(255));
        Check(y8 == 255 && cb8 >= 127 && cb8 <= 128 && cr8 >= 127 && cr8 <= 128, "TC-2 YCbCr uint8 white");
        YCbCr2RGB(r8, g8, b8, y8, cb8, cr8);
        Check(r8 > 250 && g8 > 250 && b8 > 250, "TC-2 YCbCr uint8 roundtrip white");
        float fy = 0, fcb = 0, fcr = 0, fr = 0, fg = 0, fb = 0;
        RGB2YCbCr(fy, fcb, fcr, 0.8f, 0.4f, 0.2f);
        YCbCr2RGB(fr, fg, fb, fy, fcb, fcr);
        Check(Near(fr, 0.8f, 0.002f) && Near(fg, 0.4f, 0.002f) && Near(fb, 0.2f, 0.002f), "TC-2 YCbCr float roundtrip");

        uint8 cy8 = 0, co8 = 0, cg8 = 0;
        RGB2YCoCg(cy8, co8, cg8, uint8(255), uint8(0), uint8(0));
        Check(cy8 >= 63 && cy8 <= 65 && co8 == 255 && cg8 >= 63 && cg8 <= 65, "TC-2 YCoCg uint8 red");
        YCoCg2RGB(r8, g8, b8, cy8, co8, cg8);
        Check(r8 > 250 && g8 < 5 && b8 < 5, "TC-2 YCoCg uint8 roundtrip red");
        RGB2YCoCg(cy8, co8, cg8, uint8(128), uint8(128), uint8(128));
        Check(cy8 == 128 && co8 == 128 && cg8 == 128, "TC-2 YCoCg neutral gray");

        uint8 ol8 = 0, oa8 = 0, ob8 = 0;
        RGB2OKLab(ol8, oa8, ob8, uint8(128), uint8(128), uint8(128));
        Check(ol8 > 100 && ol8 < 220 && oa8 >= 126 && oa8 <= 130 && ob8 >= 126 && ob8 <= 130, "TC-2 OKLab integer gray");
        RGB2OKLab(ol8, oa8, ob8, uint8(255), uint8(0), uint8(0));
        OKLab2RGB(r8, g8, b8, ol8, oa8, ob8);
        Check(r8 > 248 && g8 < 8 && b8 < 8, "TC-2 OKLab integer red roundtrip");

        float x = 0.0f, y = 0.0f, z = 0.0f;
        RGB2XYZ(x, y, z, 1.0f, 1.0f, 1.0f);
        Check(Near(x, 0.95047f, 1e-3f) && Near(y, 1.0f, 1e-3f) && Near(z, 1.08883f, 1e-3f), "TC-2 XYZ linear white reference");
        float xr = 0.0f, xg = 0.0f, xb = 0.0f;
        XYZ2RGB(xr, xg, xb, x, y, z);
        Check(Near(xr, 1.0f, 1e-3f) && Near(xg, 1.0f, 1e-3f) && Near(xb, 1.0f, 1e-3f), "TC-2 XYZ roundtrip");

        Check(Near(Linear2sRGB(sRGB2Linear(0.5f)), 0.5f, 1e-5f), "TC-2 sRGB scalar roundtrip");
        float lr = 0, lg = 0, lb = 0;
        Check(colorspaceToLinear(1.0f, 0.0f, 0.0f, 1000104001, lr, lg, lb)
           && Near(lr, 1.2249401f, 1e-4f) && Near(lg, -0.0420569f, 1e-4f), "TC-2 DisplayP3 primaries convert to sRGB linear");
        float rr = 0, rg = 0, rb = 0;
        Check(linearToColorspace(lr, lg, lb, 1000104001, rr, rg, rb)
           && Near(rr, 1.0f, 1e-4f) && Near(rg, 0.0f, 1e-4f) && Near(rb, 0.0f, 1e-4f), "TC-2 DisplayP3 linear inverse");
        Check(colorspaceToLinear(0.5f, 0.25f, 0.75f, 0, rr, rg, rb), "TC-2 sRGB colorspace supported");
        float b2020r = 0, b2020g = 0, b2020b = 0;
        Check(colorspaceToLinear(1.0f, 1.0f, 1.0f, 1000456002, b2020r, b2020g, b2020b)
           && Near(b2020r, 1.0f, 1e-3f) && Near(b2020g, 1.0f, 1e-3f) && Near(b2020b, 1.0f, 1e-3f), "TC-2 BT2020 white maps to white");
        const float keep = 7.0f;
        float ur = keep, ug = keep, ub = keep;
        Check(!colorspaceToLinear(0.2f, 0.2f, 0.2f, 1000379000, ur, ug, ub) && ur == keep && ug == keep && ub == keep, "TC-2 unsupported Dolby Vision reports failure");
        Check(!colorspaceToLinear(0.2f, 0.2f, 0.2f, 1000104000 + 5, ur, ug, ub) && !linearToColorspace(0.2f, 0.2f, 0.2f, 1000104000 + 5, ur, ug, ub), "TC-2 unsupported DCI-P3 reports failure");
        Check(Near(hlgToLinear(0.5f), 1.0f / 12.0f, 1e-6f) && Near(linearToHLG(1.0f / 12.0f), 0.5f, 1e-5f), "TC-2 HLG low segment uses x^2/3");
        Check(Near(hlgToLinear(linearToHLG(0.5f)), 0.5f, 1e-4f) && Near(linearToHLG(hlgToLinear(0.8f)), 0.8f, 1e-5f), "TC-2 HLG high segment roundtrip");
        Check(hlgToLinear(-0.1f) == 0.0f && linearToHLG(-0.1f) == 0.0f, "TC-2 HLG clamps negative values");
    }

    void TestPaletteAndPacking()
    {
        const COLOR invalid = static_cast<COLOR>(COLOR::RANGE_SIZE);
        Check(!IsValidColor(invalid), "TC-3 invalid palette enum detected");
        Color3ub rgb;
        Check(!GetRGB(invalid, rgb), "TC-3 GetRGB rejects invalid enum");
        Check(GetRGBA(invalid, 255) == 0 && GetABGR(invalid, 255) == 0, "TC-3 packed getters reject invalid enum");
        Check(GetColor3f(invalid) == Color3f(0, 0, 0) && GetColor4ub(invalid, 0.5f) == Color4ub(0, 0, 0, 128), "TC-3 color getters return safe fallback");
        const YCbCrf invalid_ycc = GetYCbCr(invalid);
        Check(Near(invalid_ycc.y, 0.0f) && Near(invalid_ycc.cb, 0.5f) && Near(invalid_ycc.cr, 0.5f), "TC-3 YCbCr fallback");
        Check(IsValidColor(COLOR::Red) && GetRGB(COLOR::Red, rgb) && rgb == Color3ub(255, 0, 0), "TC-3 valid palette getter");
        Check(GetRGBA(COLOR::Red, 128) == 0xFF000080u, "TC-3 RGBA packing");
        const float alpha = 0.5f;
        Check(GetColor4ub(COLOR::Red, alpha).a == 128, "TC-3 palette alpha rounds");

        const uint16 r = 0xABCD, g = 0x4567, b = 0x89EF, a = 0xC000;
        uint16 raw[4] = {r, g, b, a};
        uint32 array_value = 0;
        RGBA16toA2BGR10(&array_value, raw, 1);
        Check(RGBA16toA2BGR10(r, g, b, a) == array_value, "TC-3 RGBA16toA2BGR10 scalar matches array");
        Check((array_value & 0x3FFu) == (uint32(r) >> 6), "TC-3 A2BGR10 keeps red in low bits");

        const uint8 rgba[4] = {10, 20, 30, 255};
        const uint8 bgra[4] = {30, 20, 10, 255};
        const Color4f dr = DecodeUNormRGBA8(rgba);
        Check(Near(dr.r, 10/255.0f, 1e-6f) && Near(dr.b, 30/255.0f, 1e-6f), "TC-3 decode RGBA8 raw normalized");
        Check(DecodeUNormBGRA8(bgra) == dr, "TC-3 decode BGRA8 matches RGBA8");
        const uint32 packed = (3u << 30) | (512u << 20) | (256u << 10) | 1023u;
        const Color4f dp = DecodeUNormA2B10G10R10(packed);
        Check(Near(dp.r, 1.0f) && Near(dp.g, 256/1023.0f) && Near(dp.b, 512/1023.0f) && Near(dp.a, 1.0f), "TC-3 decode A2B10G10R10");
        const Color4f dq = DecodeUNormA2R10G10B10(packed);
        Check(Near(dq.r, 512/1023.0f) && Near(dq.g, 256/1023.0f) && Near(dq.b, 1.0f), "TC-3 decode A2R10G10B10");
        Check(ColorMaxChannelDelta(Color3f(1, 0, 0), Color3f(0, 0, 1)) == 1.0f, "TC-3 max channel delta does not clamp negative components");
        Check(ColorMaxChannelDelta(Color3f(0.5f, 0.25f, 0.2f), Color3f(0.75f, 0.5f, 0.2f)) == 0.25f, "TC-3 max channel delta value");

        Color4f pack_src(0.5f, 0.25f, 0.75f, 1.0f);
        const uint32 p1 = pack_src.packUnorm4x8();
        const uint32 p2 = PackRGBA8Float(pack_src.r, pack_src.g, pack_src.b, pack_src.a);
        Check(p1 == p2, "TC-3 ColorPacking matches GLSL UNORM byte order and rounding");
        Check(pack_src.toRGBA8() == 0x8040BFFF, "TC-3 legacy RGBA8 byte order and rounding");
    }
}

int main()
{
    hgl::logger::InitLogger(OS_TEXT("TestColorCore"));
    TestCoreTypes();
    TestColorSpaces();
    TestPaletteAndPacking();
    if (failed)
    {
        GLogError(u8"[TestColorCore] FAIL %d/%d", failed, checks);
        return 1;
    }
    GLogInfo(u8"[TestColorCore] PASS %d checks", checks);
    return 0;
}
