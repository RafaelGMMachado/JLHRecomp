struct Obj { int a; };
extern struct Obj D_003FBD58;
asm(".extern D_003FBD58, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_002fb6c0(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FBD58);
        } else {
            FUN_0017c738(&D_003FBD58, 2);
        }
    }
}
