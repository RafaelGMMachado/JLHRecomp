struct R { int type; union { float f; int *p; } u; };
struct V { short delta; short index; struct R *(*fn)(void *, int, int, int, int); };
struct O { struct V *vt; };

float FUN_0015db38(struct O *o, int a, int b, int c)
{
    struct R *r = o->vt[26].fn((char *)o + o->vt[26].delta, a, b, c, 1);
    float v = 0.0f;
    if (r && r->type == 1)
        v = r->u.f;
    return v;
}
