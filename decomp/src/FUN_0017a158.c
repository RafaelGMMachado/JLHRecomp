struct O { int a; };
struct E { int a, b, c; };
extern struct O D_003FAE28;
extern struct E D_005CD850[];
asm(".extern D_003FAE28, 4");
extern void FUN_0017c720(struct O *);
extern void FUN_0017c738(struct O *, int);

void FUN_0017a158(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            struct E *p;
            int i;
            FUN_0017c720(&D_003FAE28);
            i = 1;
            p = D_005CD850;
        again:
            p->a = 0;
            p->b = 0;
            p->c = 0;
            p++;
            if (--i != -1)
                goto again;
        } else {
            FUN_0017c738(&D_003FAE28, 2);
        }
    }
}
