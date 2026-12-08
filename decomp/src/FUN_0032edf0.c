struct Obj { int a; };
extern struct Obj D_003FC020;
asm(".extern D_003FC020, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0032edf0(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FC020);
        } else {
            FUN_0017c738(&D_003FC020, 2);
        }
    }
}
