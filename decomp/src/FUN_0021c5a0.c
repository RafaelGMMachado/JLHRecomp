/* Hypothesis: difference between a global and a field. */
struct O { char p[0x1C]; int f1C; };
extern int D_003F736C;

int FUN_0021c5a0(struct O *o)
{
    return D_003F736C - o->f1C;
}
