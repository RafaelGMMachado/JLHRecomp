/* Contrast: same C without the early `.extern` lines.  Every global access
   outside a delay slot becomes lui + %lo (25 words instead of 22). */
struct Obj { int a; };
extern struct Obj D_003FAD78;
extern float D_003FAD7C;
extern float D_003FAD80;
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_001714e8(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAD78);
            D_003FAD7C = 48.0f;
            D_003FAD80 = 84.0f;
        } else {
            FUN_0017c738(&D_003FAD78, 2);
        }
    }
}
