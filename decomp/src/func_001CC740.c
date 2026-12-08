struct E { char p[0x10]; float f; char q[0xA4]; };
struct O { char p[0x368]; int idx; };
extern struct E D_006C2D60[];

float func_001CC740(struct O *o)
{
    return D_006C2D60[o->idx].f;
}
