struct O { float a; float b; int c; };
extern float FUN_0031c6e8(void);

float FUN_00196908(struct O *o)
{
    float r;
    if (!o->c)
        r = o->b;
    else
        r = o->b + (FUN_0031c6e8() - o->a);
    return r;
}
