/* g++ static initializer shape with two objects. */
struct Obj { int a; };
extern struct Obj D_003FB028;
extern char D_003FB030[];
asm(".extern D_003FB028, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);
extern void FUN_0019cdf8(char *);
extern void FUN_0019ce30(char *, int);

void FUN_0019d728(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB028);
            FUN_0019cdf8(D_003FB030);
        } else {
            FUN_0019ce30(D_003FB030, 2);
            FUN_0017c738(&D_003FB028, 2);
        }
    }
}
