struct Obj { char pad[0x8C]; int t[10]; };

struct Obj *FUN_0038aaa8(struct Obj *o)
{
    int i = 4;
    int *p = o->t;
L:
    p[0] = 0;
    p[1] = 0;
    i--;
    p += 2;
    if (i != -1) goto L;
    return o;
}
