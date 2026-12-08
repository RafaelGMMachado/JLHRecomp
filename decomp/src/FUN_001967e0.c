extern float FUN_0031c6e8(void);
struct O { char pad[0x84]; float t; };

float FUN_001967e0(struct O *o)
{
    float now = FUN_0031c6e8();
    float t = o->t;
    float r = now - t;
    if (now < t)
        r = now + (4294967296.0f - t);
    return r;
}
