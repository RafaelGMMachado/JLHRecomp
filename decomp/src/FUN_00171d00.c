struct Obj { int a; };
extern struct Obj D_003FAD90;
asm(".extern D_003FAD90, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_00171d00(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FAD90);
        } else {
            FUN_0017c738(&D_003FAD90, 2);
        }
    }
}
