struct E { short delta; short index; void (*fn)(void *); };
struct Obj { struct E *vt; };
struct S { struct Obj *o; int v; };
extern struct S D_005EAB70[];
extern int D_003F7DA0;
extern char D_003F7D24;
asm(".extern D_003F7DA0, 4");

void FUN_00181778(void)
{
    int i = 0;

    if (D_003F7DA0 > 0) {
    again:
        do {
        } while (0);
        {
            struct Obj *o;
            int v;
            v = D_005EAB70[i].v;
            o = D_005EAB70[i].o;
            D_003F7D24 = v;
            o->vt[24].fn((char *)o + o->vt[24].delta);
            i++;
            if (i < D_003F7DA0)
                goto again;
        }
    }
    D_003F7DA0 = 0;
}
