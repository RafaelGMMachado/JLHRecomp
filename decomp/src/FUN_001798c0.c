struct O { int a; };
struct E { char x[0x1C]; };
extern struct O D_003FAE00;
extern int D_003FAE08;
extern int D_003FAE0C;
extern struct E D_005B6A80[];
asm(".extern D_003FAE00, 4");
asm(".extern D_003FAE08, 4");
extern void FUN_0017c720(struct O *);
extern void FUN_0017c738(struct O *, int);
extern void FUN_001798b0(struct E *);

void FUN_001798c0(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            struct E *p;
            int i;
            FUN_0017c720(&D_003FAE00);
            D_003FAE08 = 0;
            D_003FAE0C = 0;
            p = D_005B6A80;
            i = 0xB;
        again:
            FUN_001798b0(p);
            p++;
            if (--i != -1)
                goto again;
        } else {
            FUN_0017c738(&D_003FAE00, 2);
        }
    }
}
