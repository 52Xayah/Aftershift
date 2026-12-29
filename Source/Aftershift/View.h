#pragma once
#include "Race.h"
namespace Shift
{
using Color = unsigned;
constexpr Color Ice = 0x5cfff2, Pink = 0xff386d, White = 0xfff6e7, Dark = 0x100d26;
inline Color mix(Color a, Color b, float t)
{
    Color c = 0;
    for (int i = 0; i < 24; i += 8)
        c |= unsigned(((a >> i) & 255) * (1 - t) + ((b >> i) & 255) * t) << i;
    return c;
}
struct Number
{
    char buf[16]{};
    const char *get(int n, int digits = 1, int decimal = 0)
    {
        int p = 15;
        do
        {
            if (decimal && p == 15 - decimal)
                buf[--p] = '.';
            buf[--p] = char('0' + n % 10);
            n /= 10;
        } while (--digits > 0 || n);
        return buf + p;
    }
};
// Painter exposes filled quadrilaterals and anchored text in 1280 x 720 units.
template <class Painter> struct View
{
    Painter &out;
    const Race &g;
    void box(float x, float y, float w, float h, Color c)
    {
        out.quad(x, y, x + w, y, x + w, y + h, x, y + h, c);
    }
    void strip(float x, float y, float w, float x2, float y2, float w2, Color c)
    {
        out.quad(x - w, y, x + w, y, x2 + w2, y2, x2 - w2, y2, c);
    }
    void beam(float x, float y, float a, float b, float r, Color c)
    {
        float dx = b - x, dy = y - a;
        float k = r / (magnitude(dx) + magnitude(dy) + .001f);
        out.quad(x + dy * k, y + dx * k, b + dy * k, a + dx * k, b - dy * k, a - dx * k, x - dy * k,
                 y - dx * k, c);
    }
    void label(float x, float y, float s, const char *str, Color c = White, int anchor = 0)
    {
        out.word(x, y, s, str, c, anchor);
    }
    void sky()
    {
        float pan = g.bend() * 65 + g.side * 24;
        float sun = 862 - pan;
        for (int i = 0; i < 104; i++)
        {
            float t = i / 103.f;
            Color c =
                t < .48f ? mix(0x181438, 0x923977, t / .48f) : mix(0x923977, 0xff9856, (t - .48f) / .52f);
            box(0, i * 3.f, 1280, 4, c);
        }
        for (unsigned i = 1; i < 120; i++)
        {
            auto h = hash32(i);
            box(wrap(h % 1280 - pan * .2f, 1280), float((h >> 12) % 148), 1.f + i % 3, 1.f + i % 2, 0xfaa1ae);
        }
        for (int i = -112; i < 112; i += 2)
        {
            float w = SHIFT_SQRT(float(12544 - i * i));
            if (i < 0 || i % 16 < 13 - i / 15)
                box(sun - w, 179.f + i, w * 2, 2.3f, mix(0xfff6ac, 0xff475a, (i + 112) / 224.f));
        }
        for (int j = 0; j < 2; j++)
        {
            for (int i = -5; i < 40; i++)
            {
                float x = i * 43.f - pan * (j + 1);
                float h = 18 + hash32(i + 150 * j) % 56 + (.5f + .5f * wave(i / 6.f + 1)) * 48;
                strip(x, 312, 78, x + 13, 312 - h + j * 29, 0, j ? 0x542753 : 0x923861);
            }
        }
        for (int i = -8; i < 60; i++)
        {
            unsigned seed = hash32(i + 75);
            float x = i * 27.f - pan * 2.2f;
            float h = 19.f + seed % 70;
            if (i % 9 == 0)
                h += 54;
            float y = 311 - h;
            box(x, y, 24, h, 0x271939);
            box(x, y, 3, h, 0x673055);
            if (i % 9 == 0)
            {
                box(x + 11, y - 24, 2, 24, 0x271939);
                box(x + 10, y - 25, 4, 3, Pink);
            }
            for (int k = 0; k < 5; k++)
                if (seed & (1 << k))
                    box(x + 6, y + 4 + k * 5, 9, 2, 0xf47476);
        }
        box(0, 310, 1280, 410, 0x281638);
    }
    float center(float t) const
    {
        return 640 + g.bend() * 245 * (1 - t) * (1 - t) - g.side * 475 * t;
    }
    void track()
    {
        for (int i = 0; i < 105; i++)
        {
            float t = i / 70.f, u = (i + 1) / 70.f, x = center(t), a = center(u);
            float y = 310 + 275 * t, b = 310 + 275 * u + .8f, w = 475 * t, v = 475 * u;
            float z = 6 / (t + .007f) - 6 + g.distance;
            auto band = [&](float offset, float r, Color c) {
                strip(x + offset * w, y, w * r, a + offset * v, b, v * r, c);
            };
            bool alt = wrap(z, 8) < 4;
            if (alt)
                box(0, y, 1280, b - y, 0x351c42);
            band(0, 1.07f, alt ? Pink : White);
            band(0, 1, alt ? 0x19172e : 0x1e1933);
            for (int d = -1; d <= 1; d += 2)
            {
                band(d * .962f, .008f, 0xff7992);
                if (wrap(z, 12) < 6)
                    band(d * .31f, .008f, 0xc78296);
                band(d * .77f, .048f, 0x221c39);
            }
            if (z >= 4200 && z < 4204)
                for (int j = -8; j < 8; j++)
                    band((j + .5f) / 8, .063f, (j + int(z * 2)) % 2 ? White : Dark);
        }
        for (int i = 13; i >= 0; i--)
        {
            float z = i * 15 + 15 - wrap(g.distance, 15);
            float t = 6 / z, y = 310 + 275 * t;
            for (int d = -1; d <= 1; d += 2)
            {
                float x = center(t) + d * 540 * t;
                if (x < -350 || x > 1630)
                    continue;
                box(x - 6 * t, y - 94 * t, 12 * t, 94 * t, Dark);
                box(x - 4 * t, y - 90 * t, 8 * t, 58 * t, Ice);
                if ((i + int(g.distance / 15)) % 3)
                    continue;
                float p = x + d * 150 * t, q = y - 500 * t;
                strip(p - d * 55 * t, y, 19 * t, p, q, 8 * t, Dark);
                for (int k = -3; k <= 3; k++)
                {
                    float dx = k * 64 * t, dy = (k * k * 13 - 85) * t;
                    strip(p, q, 9 * t, p + dx * .62f, q + dy, 17 * t, Dark);
                    strip(p + dx * .62f, q + dy, 17 * t, p + dx * 1.14f, q + dy + 91 * t, 0, Dark);
                }
            }
        }
        for (int i = g.mode == Attract ? 0 : g.resolved + 5; i > g.resolved; i--)
        {
            float z = g.relative(i);
            if (z < 0 || i > 60)
                continue;
            float t = 6 / (z + 6), x = center(t) + Race::lane(i) * 475 * t, y = 310 + 275 * t;
            if (i == 60)
            {
                x = center(t);
                for (int d = -1; d <= 1; d += 2)
                    box(x + d * 485 * t - 18 * t, y - 360 * t, 36 * t, 360 * t, Ice);
                box(x - 503 * t, y - 380 * t, 1006 * t, 90 * t, Dark);
                label(x, y - 335 * t, 66 * t, "FINISH", Ice, 1);
                continue;
            }
            if (Race::cell(i))
            {
                y -= (76 + wave(g.clock * 1.5f) * 9) * t;
                for (int k = 0; k < 3; k++)
                {
                    float r = (58 - 17 * k) * t;
                    out.quad(x, y - r, x + r * .77f, y, x, y + r, x - r * .77f, y, k == 1 ? 0x146077 : Ice);
                }
            }
            else
            {
                box(x - 78 * t, y - 84 * t, 156 * t, 84 * t, Dark);
                box(x - 76 * t, y - 80 * t, 152 * t, 63 * t, Pink);
                for (int j = -1; j <= 1; j++)
                    strip(x + (j * 45 - 12) * t, y - 18 * t, 11 * t, x + (j * 45 + 12) * t, y - 80 * t,
                          11 * t, White);
            }
        }
    }
    void car()
    {
        float x = 640 + g.steer * 14 + (g.flash > 0 ? wave(g.clock * 36) * 9 : 0);
        float y = 585 + wave(g.clock * 3) * 1.2f;
        auto panel = [&](float top, float w, float bottom, float v, Color c) {
            strip(x - g.steer * top * .17f, y - top, w, x - g.steer * bottom * .17f, y - bottom, v, c);
        };
        panel(28, 104, -10, 141, 0x0d0a20);
        for (int d = -1; d <= 1; d += 2)
        {
            box(x + d * 86 - 20, y - 48, 40, 48, 0x08081b);
            if (g.boosting)
                strip(x + d * 70, y - 12, 20, x + d * 89, y + 60 + wave(g.clock * 30) * 28, 1, Ice);
        }
        panel(108, 53, 56, 105, 0xffb678);
        panel(103, 51, 64, 86, 0x252046);
        panel(98, 48, 88, 58, 0x683866);
        for (int i = 0; i < 4; i++)
            panel(85.f - i * 6, 61.f + i * 4, 83.f - i * 6, 64.f + i * 4, Dark);
        panel(64, 106, 20, 101, 0xbf1855);
        panel(63, 110, 54, 110, 0xff755e);
        panel(54, 111, 26, 106, 0x310f30);
        panel(23, 106, 10, 96, 0x531435);
        panel(12, 97, 6, 87, Dark);
        for (int d = -1; d <= 1; d += 2)
        {
            float a = x + d * 67 - g.steer * 6;
            box(a - 34, y - 50, 68, 18, Pink);
            for (int j = -1; j <= 1; j++)
                box(a + j * 21 - 8, y - 47, 16, 10, 0xffddb4);
            box(x + d * 71 - 14, y - 19, 28, 9, g.boosting ? White : Dark);
            box(x + d * 100 - 6 - g.steer * 12, y - 76, 14, 15, Dark);
        }
        panel(81, 119, 74, 119, Dark);
        panel(82, 119, 80, 119, 0xff8575);
        box(x - 23, y - 39, 46, 15, White);
        label(x, y - 31, 11, "AS  01", Dark, 1);
    }
    void draw()
    {
        sky();
        track();
        car();
        Number n;
        if (g.mode == Attract)
        {
            label(53, 64, 19, "A R C A D E     /     0 1", Ice);
            label(48, 137, 86, "AFTERSHIFT", Dark);
            label(45, 131, 86, "AFTERSHIFT");
            box(46, 181, 460, 42, Dark);
            label(54, 202, 24, "SUNSET RUN    /    4.2 KM    /    78 SEC");
            box(48, 617, 318, 60, Ice);
            label(207, 647, 23, "ENTER    /    RACE", Dark, 1);
            box(758, 610, 498, 84, Dark);
            label(1226, 638, 19, "A D   STEER      S   BRAKE      SPACE   BOOST", White, 2);
            label(1226, 668, 16, "COLLECT DIAMONDS    /    DODGE BARRIERS", Ice, 2);
            return;
        }
        if (g.mode == Drive)
        {
            label(42, 44, 17, "TIME LEFT", Ice);
            label(40, 91, 55, n.get(int(g.timeLeft * 10), 2, 1), g.timeLeft < 10 ? Pink : White);
            box(385, 45, 510, 6, 0x553557);
            box(385, 45, 510 * g.distance / 4200, 6, Ice);
            for (int i = 0; i <= 3; i++)
                box(384 + 170.f * i, 41, 3, 14, White);
            label(640, 81, 18,
                  g.stage == 0   ? "01   /   COAST"
                  : g.stage == 1 ? "02   /   RIDGE"
                                 : "03   /   SKYLINE",
                  White, 1);
            label(1236, 45, 18, "METERS LEFT", Ice, 2);
            label(1236, 86, 44, n.get(int(4200 - g.distance)), White, 2);
            box(28, 603, 155, 106, Dark);
            box(888, 610, 367, 79, Dark);
            label(46, 644, 58, n.get(int(g.speed * 3.6f), 3));
            label(48, 688, 16, "KM / H", Ice);
            label(1230, 632, 20, g.boosting ? "BOOST ACTIVE" : "SPACE   /   BOOST", Ice, 2);
            for (int i = 0; i < 20; i++)
                box(914.f + i * 16, 657, 13, 18, i * 5 < g.energy ? Ice : 0x51345d);
            if (g.flash > 0)
                label(640, 414, 32, "IMPACT", Pink, 1);
            else if (g.pickup > 0)
                label(640, 414, 28, "CHARGED", Ice, 1);
            else if (magnitude(g.side) > .94f)
                label(640, 414, 24, "OFF ROAD", Pink, 1);
            if (g.boosting)
                for (unsigned i = 0; i < 30; i++)
                {
                    auto h = hash32(i);
                    float x = (i % 2 ? 1 : -1) * (310.f + h % 420),
                          y = wrap((h >> 9) % 720 + g.clock * 930, 720);
                    beam(640 + x, y, 640 + x * 1.13f, y + (y - 310) * .13f, 1, Ice);
                }
            return;
        }
        box(318, 168, 644, 380, Dark);
        box(318, 168, 644, 5, Ice);
        label(640, 226, 18, "AFTERSHIFT     /     SUNSET RUN", Ice, 1);
        label(640, 300, 56, g.mode == Hold ? "PAUSED" : g.mode == Finish ? "FINISH" : "TIME UP", White, 1);
        label(640, 375, 28, n.get(int(g.elapsed * 100), 3, 2), White, 1);
        label(475, 375, 28, n.get(g.cells), Ice, 1);
        label(805, 375, 28, n.get(g.hits), Pink, 1);
        label(475, 407, 15, "CELLS", White, 1);
        label(640, 407, 15, "SECONDS", White, 1);
        label(805, 407, 15, "HITS", White, 1);
        label(640, 488, 21, g.mode == Hold ? "P   /   RESUME" : "ENTER   /   RETRY", Ice, 1);
    }
};
} // namespace Shift
