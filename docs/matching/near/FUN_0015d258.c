struct R { int type; union { float f; struct { int pad; int *p; } s; } u; };
struct V { short delta; short index; struct R *(*fn)(void *, int, int, int, int); };
struct O { struct V *vt; };

int FUN_0015d258(struct O *o, int a, int b, int c)
{
    struct R *r = o->vt[5].fn((char *)o + o->vt[5].delta, a, b, c, 1);
    if (r && r->type == 3)
        return *r->u.s.p;
    return 0;
}
