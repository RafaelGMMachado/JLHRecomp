/* g++ static initializer shape: construct a small object and two floats
   (priority 0xFFFF), or destroy the object.  The three objects live in .sbss
   and every access is %gp_rel: ps2eeas 1.8.19 is single-pass and only uses
   $gp in macro mode when `.extern sym,size` was seen before the use, while
   cc1 prints its .extern list at the end of the file. */
struct Obj { int a; };
extern struct Obj D_003FB358;
extern float D_003FB35C;
extern float D_003FB360;
asm(".extern D_003FB358, 4");
asm(".extern D_003FB35C, 4");
asm(".extern D_003FB360, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_0020e618(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB358);
            D_003FB35C = 48.0f;
            D_003FB360 = 84.0f;
        } else {
            FUN_0017c738(&D_003FB358, 2);
        }
    }
}
