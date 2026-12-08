struct Obj { int a; };
extern struct Obj D_003FBF70;
asm(".extern D_003FBF70, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0031e0c0(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FBF70);
        } else {
            FUN_0017c738(&D_003FBF70, 2);
        }
    }
}
