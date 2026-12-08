struct Obj { char pad[4]; int *f4; char pad2[0x14]; int f1C; };

void FUN_0017cc70(struct Obj *o, int *n)
{
    int c = o->f1C;
    int *t = o->f4;
    o->f1C = c - 1;
    *n = (int)t;
    o->f4 = n;
}
