struct Obj { int a; };
struct Vec { float x, y, z; };
extern struct Obj D_003FAA48;
extern float D_003FAA50;
extern int D_003FAA54;
extern struct Vec D_004D5838;
asm(".extern D_003FAA48, 4");
asm(".extern D_003FAA50, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);

void FUN_00145c58(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAA48);
            D_003FAA50 = 0.0f;
            D_003FAA54 = 0;
            D_004D5838.z = D_004D5838.x = D_004D5838.y = D_003FAA50;
        } else {
            FUN_0017c738(&D_003FAA48, 2);
        }
    }
}
