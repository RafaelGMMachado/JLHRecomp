struct Vec { int a, b, c; };
struct V2 { short delta; short idx; unsigned long (*fn)(void *); };
struct Sub { struct V2 *vt; };
struct O { int vt; char pad[0x54]; struct Sub sub; char pad2[0x30C]; int x368; };
extern void FUN_001631a0(int, struct Vec *, long, int);

void FUN_001c8b68(struct O *o)
{
    struct Vec *r;
    struct Sub *s;
    struct Vec v;
    unsigned long f;

    {
        /* a mesma variavel guarda a vtable e depois o ponteiro de funcao */
        int t = o->vt;
        int delta = *(short *)(t + 8);

        t = *(int *)(t + 0xC);
        r = ((struct Vec *(*)(void *))t)((char *)o + delta);
    }
    s = &o->sub;
    v = *r;
    f = s->vt[7].fn((char *)s + s->vt[7].delta);

    FUN_001631a0(o->x368, &v, (f >> 35) & 1, 1);
}
