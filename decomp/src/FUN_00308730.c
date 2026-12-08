/* g++ static initializer shape: construct a small object and two floats
   (priority 0xFFFF), or destroy the object.  The three objects live in .sbss
   and every access is %gp_rel: ps2eeas 1.8.19 is single-pass and only uses
   $gp in macro mode when `.extern sym,size` was seen before the use, while
   cc1 prints its .extern list at the end of the file. */
struct Obj { int a; };
extern struct Obj D_003FBDF0;
extern float D_003FBDF4;
extern float D_003FBDF8;
asm(".extern D_003FBDF0, 4");
asm(".extern D_003FBDF4, 4");
asm(".extern D_003FBDF8, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_00308730(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBDF0);
            D_003FBDF4 = 48.0f;
            D_003FBDF8 = 84.0f;
        } else {
            FUN_0017c738(&D_003FBDF0, 2);
        }
    }
}
