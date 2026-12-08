/* g++ static initializer shape with two objects. */
struct Obj { int a; };
extern struct Obj D_003FA998;
extern char D_004C2200[];
asm(".extern D_003FA998, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);
extern void FUN_00118358(char *);
extern void FUN_001183a0(char *, int);

void FUN_001191c8(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FA998);
            FUN_00118358(D_004C2200);
        } else {
            FUN_001183a0(D_004C2200, 2);
            FUN_0017c738(&D_003FA998, 2);
        }
    }
}
