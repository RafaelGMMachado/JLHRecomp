asm(".extern D_003F7DF8, 4");
struct E { int v; char pad[0x34]; };
extern int D_003F7DF8;
extern char D_005ECA50[];

void FUN_00189fa8(int i, float t)
{
    if (D_003F7DF8) {
        int n = (int)(t * 60.0f);
        struct E *e = (struct E *)D_005ECA50 + i;
        e = (struct E *)((char *)e + 0x28);
        if (e->v < n)
            e->v = n;
    }
}
