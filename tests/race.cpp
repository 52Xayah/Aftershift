#include "../Source/Aftershift/Race.h"
#include <cassert>
#include <cstdio>
using namespace Shift;
int main()
{
    Race r;
    r.frame(0, Start);
    assert(r.mode == Drive);
    r.frame(.04f, Pause);
    r.frame(.05f, 0);
    assert(r.elapsed == 0 && r.mode == Hold);
    r.frame(.05f, Pause);
    assert(r.elapsed > 0 && r.mode == Drive);
    r.frame(.05f, Turbo);
    assert(r.boosting && r.energy < 50);
    r.frame(0, Restart);
    assert(r.energy == 50 && r.distance == 0);
    for (int i = 0; i < 10000; i++)
        r.frame(Race::Step, Brake);
    assert(r.mode == Timeout);
    r.frame(0, Start);
    for (int i = 0; i < 10000 && r.mode == Drive; i++)
    {
        int next = r.resolved + 1;
        float lane = Race::lane(next);
        float aim = Race::cell(next) ? lane : (magnitude(lane) < .1f ? .55f : 0.f);
        float error = aim - r.side - r.steer * .13f;
        int key = error > .025f ? Right : error < -.025f ? Left : 0;
        r.frame(Race::Step, key | Turbo);
    }
    printf("Time %.2f, hits %d, pickups %d, distance %.1f\n", r.elapsed, r.hits, r.cells, r.distance);
    assert(r.mode == Finish && r.cells > 0);
    r.frame(0, Restart);
    r.distance = 139.8f;
    r.speed = 60;
    r.side = Race::lane(2);
    r.resolved = 1;
    r.frame(.025f, 0);
    assert(r.hits == 1 && r.speed < 30);
    Race a, b;
    a.frame(0, Start);
    b.frame(0, Start);
    for (int i = 0; i < 300; i++)
        a.frame(1.f / 30, 0);
    for (int i = 0; i < 1200; i++)
        b.frame(1.f / 120, 0);
    assert(magnitude(a.distance - b.distance) < 1);
    puts("All race checks passed.");
}
