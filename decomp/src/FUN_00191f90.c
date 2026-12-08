struct V { int x, y, z; };
struct E { char b[0x1C]; };
struct O { struct E e[64]; struct V a; struct V b; };
extern void FUN_00388948(void *);
static inline void set(struct V *v) { v->x = 0; v->y = 0; v->z = 0; }

struct O *FUN_00191f90(struct O *o)
{
    struct E *p = o->e;
    int n = 63;
again:
    do { } while (0);
        FUN_00388948(p);
        n--;
        p++;
    if (n != -1)
        goto again;
    set(&o->a);
    set(&o->b);
    return o;
}
