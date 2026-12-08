struct R { int type; union { float f; int *p; } u; };
struct V { short delta; short index; struct R *(*fn)(void *, int, int, int, int); };
struct O { struct V *vt; };

int FUN_0015d600(struct O *o, int a, int b, int c)
{
    struct R *r = o->vt[5].fn((char *)o + o->vt[5].delta, a, b, c, 1);
    if (r && r->type != 0)
        return 1;
    return 0;
}
