struct O { float a; float b; int c; };
extern float FUN_0031c6e8(void);

float FUN_001968b0(struct O *o)
{
    float r;
    if (o->c)
        o->b += FUN_0031c6e8() - o->a;
    r = o->b;
    o->c = 0;
    return r;
}
