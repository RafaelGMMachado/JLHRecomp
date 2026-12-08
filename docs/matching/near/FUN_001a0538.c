struct V3 { float x, y, z; };
struct V { short d; short i; struct V3 *(*fn)(void *); };
struct O { struct V *vt; };
extern int FUN_00162a20(struct V3 *, float);
extern void FUN_001a05a8(struct O *);

void FUN_001a0538(struct O *o)
{
    struct V3 v = *o->vt[1].fn((char *)o + o->vt[1].d);
    if (FUN_00162a20(&v, 750.0f))
        FUN_001a05a8(o);
}
