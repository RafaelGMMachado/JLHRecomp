typedef unsigned long u64;
struct S { int a, b, c; };
struct O { char pad[8]; float f8; char pad2[0x44]; u64 f50; };
extern void FUN_00196008(struct O *);
extern void FUN_00195fe8(struct O *);

void FUN_00188f00(struct O *o, float v)
{
    FUN_00196008(o);
    o->f8 = v;
    if ((o->f50 & 0x18200) == 0x10000)
        FUN_00195fe8(o);
}
