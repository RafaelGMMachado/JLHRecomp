typedef unsigned long u64;
struct O { char pad[0x20]; int f20; int f24; char pad2[0x28]; u64 f50; };
extern struct O D_006C7400;
extern char D_003FAF50[8];
extern void FUN_00174ae0(int);
extern void FUN_00174bc8(void *, int *, struct O *);
extern void FUN_00182690(struct O *);

void FUN_00182110(struct O *o)
{
    if (o != &D_006C7400) {
        if (o->f24)
            FUN_00174ae0(o->f24);
        FUN_00174bc8(D_003FAF50, &o->f20, o);
        FUN_00182690(o);
        o->f50 = (o->f50 & ~0x10) | 0x100;
    }
}
