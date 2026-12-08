struct E { char p[0x10]; float f; char q[0xA4]; };
struct O { char p[0x368]; int idx; };
extern struct E D_006C2D60[];

void func_001CC720(struct O *o, float x)
{
    D_006C2D60[o->idx].f = x;
}
