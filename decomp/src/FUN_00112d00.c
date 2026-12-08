struct O { char p0[0x39C]; void *x39C; char p3A0[0x30]; void *vt; };
extern char D_003B1AD0[];
extern void FUN_0017b458(void *);
extern void FUN_0017c7e8(void *);
void FUN_00112d00(struct O *o, int flags)
{
    o->vt = D_003B1AD0;
    FUN_0017b458(o->x39C);
    if (flags & 1) {
        FUN_0017c7e8(o);
    }
}
