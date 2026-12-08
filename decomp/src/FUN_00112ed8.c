struct V3 { int x, y, z; };
struct O { char p0[0x300]; char x300[0xA0]; int x3A0; int x3A4; };
extern void FUN_00180560(int, int, int, struct V3 *, void *, int, int, int, int);
void FUN_00112ed8(struct O *o, struct V3 *v, int x)
{
    struct V3 t = *v;
    FUN_00180560(o->x3A0, o->x3A4, x, &t, o->x300, 0, -1, 0, 0);
}
