struct O { char p[0x5A8]; int f; };
extern void FUN_001be3a0(struct O *);
extern void FUN_001be448(struct O *);

struct O *FUN_001be368(struct O *o)
{
    o->f = 0;
    FUN_001be3a0(o);
    FUN_001be448(o);
    return o;
}
