extern int D_003F736C;
typedef struct { char pad[0x72C]; int items[22]; int cur; char pad2[4]; int x78C; } Inner;
typedef struct { Inner *p; int x4; int x8; } Obj;

void FUN_001d95e0(Obj *o)
{
    if (D_003F736C >= o->x8) {
        Inner *p = o->p;
        int it = p->items[p->cur];
        int t = *(int *)(it + 0xC);
        int delta = *(short *)(t + 0x28);
        t = *(int *)(t + 0x2C);
        if (((int (*)())t)(it + delta, 5))
            p->x78C = 5;
    }
}
