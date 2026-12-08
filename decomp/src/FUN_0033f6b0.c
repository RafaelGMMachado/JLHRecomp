struct Obj { int a; };
extern struct Obj D_003FC078;
asm(".extern D_003FC078, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0033f6b0(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FC078);
        } else {
            FUN_0017c738(&D_003FC078, 2);
        }
    }
}
