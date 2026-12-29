#include <cmath>
#include <cassert>
#include <cstdio>
#define SHIFT_SQRT std::sqrt
#include "../Source/Aftershift/View.h"
struct Count
{
    int quads = 0, labels = 0;
    void quad(float a, float b, float c, float d, float e, float f, float g, float h, unsigned col)
    {
        assert(std::isfinite(a + b + c + d + e + f + g + h));
        assert(col <= 0xffffff);
        quads++;
    }
    void word(float x, float y, float s, const char *text, unsigned color, int a)
    {
        assert(color <= 0xffffff && text && *text && std::isfinite(x + y + s) && s > 0 && a >= 0 && a < 3);
        labels++;
    }
};
int main()
{
    Shift::Race r;
    int peak = 0;
    for (int i = 0; i < 5500; ++i)
    {
        r.frame(1.f / 60, i == 90 ? 16 : i == 222 ? 32 : i == 255 ? 32 : i % 103 < 40 ? 1 : 2);
        Count c;
        Shift::View<Count>{c, r}.draw();
        assert(c.quads < 3000 && c.quads > 500 && c.labels > 3);
        if (c.quads > peak)
            peak = c.quads;
    }
    printf("5500 simulated frames, max %d quads, mode %d\n", peak, r.mode);
}
