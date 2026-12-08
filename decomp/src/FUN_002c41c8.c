/* g++ static initializer shape: construct a small object and two floats
   (priority 0xFFFF), or destroy the object.  The three objects live in .sbss
   and every access is %gp_rel: ps2eeas 1.8.19 is single-pass and only uses
   $gp in macro mode when `.extern sym,size` was seen before the use, while
   cc1 prints its .extern list at the end of the file. */
struct Obj { int a; };
extern struct Obj D_003FBB68;
extern float D_003FBB6C;
extern float D_003FBB70;
asm(".extern D_003FBB68, 4");
asm(".extern D_003FBB6C, 4");
asm(".extern D_003FBB70, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_002c41c8(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBB68);
            D_003FBB6C = 48.0f;
            D_003FBB70 = 84.0f;
        } else {
            FUN_0017c738(&D_003FBB68, 2);
        }
    }
}
