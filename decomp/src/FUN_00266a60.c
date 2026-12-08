/* Hypothesis: no bits of 0x38. */
struct O { char p[8]; int f8; };

int FUN_00266a60(struct O *o)
{
    return (o->f8 & 0x38) == 0;
}
