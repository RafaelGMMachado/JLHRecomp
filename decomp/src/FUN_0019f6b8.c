struct V { short d; short i; void (*fn)(void *, int); };
struct O { char p0[0xC]; int id; char p1[0x1C]; struct V *vt; };
extern void FUN_00380ec0(int, char *, int, int);
extern char D_003D2FA8[];
extern int D_003F736C;

void FUN_0019f6b8(struct O *o)
{
    FUN_00380ec0(0x40, D_003D2FA8, o->id, D_003F736C);
    if (o != 0) {
        struct V *e = &o->vt[1];
        e->fn((char *)o + e->d, 3);
    }
}
