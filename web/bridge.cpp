#define SHIFT_SQRT __builtin_sqrtf
#include "../Source/Aftershift/View.h"
extern "C"
{
    __attribute__((import_module("env"), import_name("polygon"))) void polygon(float, float, float, float,
                                                                               float, float, float, float,
                                                                               unsigned);
    __attribute__((import_module("env"), import_name("caption"))) void caption(float, float, float,
                                                                               const char *, unsigned, int);
    struct Canvas
    {
        void quad(float x, float y, float a, float b, float c, float d, float e, float f, unsigned color)
        {
            polygon(x, y, a, b, c, d, e, f, color);
        }
        void word(float x, float y, float size, const char *str, unsigned color, int anchor)
        {
            caption(x, y, size, str, color, anchor);
        }
    };
    Shift::Race race;
    __attribute__((export_name("frame"))) int frame(float dt, int keys)
    {
        race.frame(dt, keys);
        Canvas canvas;
        Shift::View<Canvas>{canvas, race}.draw();
        return int(race.mode);
    }
    __attribute__((export_name("info"))) float info(int k)
    {
        switch (k)
        {
        case 0:
            return race.speed;
        case 1:
            return race.cells;
        case 2:
            return race.hits;
        case 3:
            return race.elapsed;
        case 4:
            return race.distance;
        case 5:
            return race.side;
        default:
            return race.boosting;
        }
    }
}
