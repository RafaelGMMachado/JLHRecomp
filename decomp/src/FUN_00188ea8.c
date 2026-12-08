typedef unsigned long u64;
struct S { int a, b, c; };
struct O { char pad[4]; short f4; char pad2[0x4A]; u64 f50; };
extern void FUN_00196008(struct O *);
extern void FUN_00195fe8(struct O *);

void FUN_00188ea8(struct O *o, short v)
{
    FUN_00196008(o);
    o->f4 = v;
    if ((o->f50 & 0x18200) == 0x10000)
        FUN_00195fe8(o);
}
