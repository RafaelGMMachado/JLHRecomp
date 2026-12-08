struct Vec { int a, b, c; };
struct O { char *vt; char pad[0x54]; int x58; };
extern char D_003B7938[];
extern void FUN_00188550(struct O *, int, struct Vec *, int);
extern long FUN_00188fc8(struct O *);
extern void FUN_00188fd0(struct O *, long);

struct O *FUN_001b3a70(struct O *o, struct Vec *v, int c)
{
    struct Vec t = *v;

    FUN_00188550(o, 0, &t, c);
    o->x58 = 0;
    o->vt = D_003B7938;
    FUN_00188fd0(o, FUN_00188fc8(o) | 0x8200200);
    return o;
}
