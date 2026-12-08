asm(".extern D_003FB1A0, 4");
struct A { char pad[0x5AC]; };
extern struct A D_006C1DF8[];
extern int D_003FB1A0;
extern void FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void FUN_001be368(struct A *);

void FUN_001bf8c0(int init, int prio)
{
    struct A *p;
    int i;

    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB1A0);
            i = 1;
            p = D_006C1DF8;
            do { } while (0);
        loop:
            do { } while (0);
            FUN_001be368(p);
            i--;
            p++;
            if (i != -1)
                goto loop;
        } else {
            FUN_0017c738(&D_003FB1A0, 2);
        }
    }
}
