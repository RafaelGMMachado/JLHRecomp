struct Vec { int a, b, c; };
struct V1 { short delta; short idx; struct Vec *(*fn)(void *); };
struct V2 { short delta; short idx; unsigned long (*fn)(void *); };
struct Sub { struct V2 *vt; };
struct O { struct V1 *vt; char pad[0x54]; struct Sub sub; char pad2[0x30C]; int x368; };
extern void FUN_001631a0(int, struct Vec *, long, int);

void FUN_001c8b68(struct O *o)
{
    struct Vec *r = o->vt[1].fn((char *)o + o->vt[1].delta);
    struct Sub *s = &o->sub;
    struct Vec v = *r;
    unsigned long f = s->vt[7].fn((char *)s + s->vt[7].delta);

    FUN_001631a0(o->x368, &v, (f >> 35) & 1, 1);
}
