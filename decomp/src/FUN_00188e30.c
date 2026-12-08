typedef unsigned long u64;
struct S { int a, b, c; };
struct O { char pad[0x38]; struct S s; char pad2[0xC]; u64 f50; };
extern void FUN_00196008(struct O *);
extern void FUN_00195fe8(struct O *);
extern void FUN_00182558(struct O *);

void FUN_00188e30(struct O *o, struct S *p)
{
    FUN_00196008(o);
    o->s = *p;
    if ((o->f50 & 0x18200) == 0x10000)
        FUN_00195fe8(o);
    FUN_00182558(o);
}
