struct Obj { int a; };
extern struct Obj D_003FAAF0;
extern int D_003FAA68;
extern int D_00572860[];
asm(".extern D_003FAAF0, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_0014f840(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAAF0);
            D_00572860[0] = D_003FAA68;
        } else {
            FUN_0017c738(&D_003FAAF0, 2);
        }
    }
}
