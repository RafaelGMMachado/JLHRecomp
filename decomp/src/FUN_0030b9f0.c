/* g++ static initializer shape: construct a small object and two floats
   (priority 0xFFFF), or destroy the object.  The three objects live in .sbss
   and every access is %gp_rel: ps2eeas 1.8.19 is single-pass and only uses
   $gp in macro mode when `.extern sym,size` was seen before the use, while
   cc1 prints its .extern list at the end of the file. */
struct Obj { int a; };
extern struct Obj D_003FBE38;
extern float D_003FBE3C;
extern float D_003FBE40;
asm(".extern D_003FBE38, 4");
asm(".extern D_003FBE3C, 4");
asm(".extern D_003FBE40, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_0030b9f0(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBE38);
            D_003FBE3C = 48.0f;
            D_003FBE40 = 84.0f;
        } else {
            FUN_0017c738(&D_003FBE38, 2);
        }
    }
}
