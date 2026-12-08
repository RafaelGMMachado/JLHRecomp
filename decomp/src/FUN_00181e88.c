typedef unsigned long u64;
struct O { char pad[0x24]; int f24; char pad2[0x28]; u64 f50; };
extern int FUN_00188fc8(struct O *);
extern void FUN_00174ae0(int);
extern void FUN_00174bc8(void *, int *, struct O *);
extern char D_003FAF48[8];

void FUN_00181e88(struct O *o)
{
    if (!(FUN_00188fc8(o) & 0x100)) {
        if (o->f24)
            FUN_00174ae0(o->f24);
        FUN_00174bc8(D_003FAF48, &o->f24, o);
        o->f50 = (o->f50 & ~0xF0) | 0x80;
    }
}
