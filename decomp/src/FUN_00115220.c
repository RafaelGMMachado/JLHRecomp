/* g++ static initializer shape: construct (priority 0xFFFF) or destroy a small object. */
struct Obj { int a; };
extern struct Obj D_003FA968;
asm(".extern D_003FA968, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_00115220(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init)
            FUN_0017c720(&D_003FA968);
        else
            FUN_0017c738(&D_003FA968, 2);
    }
}
