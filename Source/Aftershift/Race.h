#pragma once
namespace Shift
{
inline float limit(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}
inline float magnitude(float x)
{
    return x < 0 ? -x : x;
}
inline float wrap(float x, float n)
{
    float r = x - int(x / n) * n;
    return r < 0 ? r + n : r;
}
inline float wave(float x)
{
    float a = wrap(x, 2) - 1;
    return 4 * a * (magnitude(a) - 1);
}
inline unsigned hash32(unsigned x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
enum Key
{
    Left = 1,
    Right = 2,
    Brake = 4,
    Turbo = 8,
    Start = 16,
    Pause = 32,
    Restart = 64
};
enum Mode
{
    Attract,
    Drive,
    Hold,
    Finish,
    Timeout
};
struct Race
{
    static constexpr float Goal = 4200;
    static constexpr float Step = 1.f / 120;
    Mode mode = Attract;
    float distance = 0, speed = 0, side = 0, steer = 0, energy = 50, timeLeft = 78;
    float clock = 0, debt = 0, flash = 0, pickup = 0, elapsed = 0;
    int hits = 0, cells = 0, previous = 0, stage = 0;
    bool boosting = false;
    // Road events sit at 70 m intervals. Each can resolve only once.
    int resolved = 0;
    float bend() const
    {
        return 0.68f * wave(distance / 420) + 0.32f * wave(distance / 163 + 0.28f);
    }
    static bool cell(int i)
    {
        return i % 3 == 1;
    }
    static float lane(int i)
    {
        return i == 1 ? 0 : 0.62f * (int(hash32(i + 4) % 3) - 1);
    }
    float relative(int i) const
    {
        return i * 70.f - distance;
    }
    void step(int keys)
    {
        clock += Step;
        if (mode == Attract)
        {
            distance = wrap(distance + Step * 22, 420);
            return;
        }
        if (mode != Drive)
            return;
        elapsed += Step;
        timeLeft -= Step;
        flash = limit(flash - Step, 0, 1);
        pickup = limit(pickup - Step, 0, 1);
        float input = float(!!(keys & Right) - !!(keys & Left));
        steer += (input - steer) * Step * 10;
        bool verge = magnitude(side) > .94f;
        boosting = (keys & Turbo) && energy > 0 && !verge && !(keys & Brake);
        if (boosting)
            energy = limit(energy - Step * 20, 0, 100);
        float target = verge ? 29.f : (keys & Brake) ? 32.f : boosting ? 97.f : 65.f;
        speed += limit(target - speed, -47 * Step, (boosting ? 36 : 19) * Step);
        side = limit(side + (steer * 1.48f - bend() * speed * 0.008f) * Step, -1.17f, 1.17f);
        distance += speed * Step;
        int i = resolved + 1;
        if (relative(i) <= 0 && i < 60)
        {
            resolved = i;
            if (magnitude(side - lane(i)) < (cell(i) ? .245f : .29f))
            {
                if (cell(i))
                {
                    energy = limit(energy + 28, 0, 100);
                    cells++;
                    pickup = .48f;
                }
                else
                {
                    speed *= .43f;
                    hits++;
                    flash = .55f;
                }
            }
        }
        stage = int(distance / 1400);
        if (distance >= Goal)
        {
            mode = Finish;
            distance = Goal;
        }
        else if (timeLeft <= 0)
        {
            mode = Timeout;
            timeLeft = 0;
        }
    }
    void frame(float dt, int keys)
    {
        int press = keys & ~previous;
        if ((press & Restart) || ((press & Start) && mode != Drive && mode != Hold))
        {
            *this = Race{};
            mode = Drive;
        }
        else if (press & Pause)
        {
            if (mode == Drive)
                mode = Hold;
            else if (mode == Hold)
                mode = Drive;
        }
        previous = keys;
        if (mode == Hold)
            return;
        debt += limit(dt, 0, .1f);
        while (debt >= Step)
        {
            step(keys);
            debt -= Step;
        }
    }
};
} // namespace Shift
