/* g++ static initializer shape with two objects. */
struct Obj { int a; };
extern struct Obj D_003FB580;
extern char D_006C7400[];
asm(".extern D_003FB580, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);
extern void FUN_00278fa0(char *);
extern void FUN_00278fd8(char *, int);

void FUN_0025a2b8(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB580);
            FUN_00278fa0(D_006C7400);
        } else {
            FUN_00278fd8(D_006C7400, 2);
            FUN_0017c738(&D_003FB580, 2);
        }
    }
}
