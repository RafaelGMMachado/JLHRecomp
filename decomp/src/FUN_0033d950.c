struct Obj { int a; };
extern struct Obj D_003FC070;
asm(".extern D_003FC070, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0033d950(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FC070);
        } else {
            FUN_0017c738(&D_003FC070, 2);
        }
    }
}
