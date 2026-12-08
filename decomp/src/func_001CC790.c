struct E { char p[0xC]; float f; char q[0xA8]; };
struct O { char p[0x368]; int idx; };
extern struct E D_006C2D60[];

float func_001CC790(struct O *o)
{
    return D_006C2D60[o->idx].f;
}
