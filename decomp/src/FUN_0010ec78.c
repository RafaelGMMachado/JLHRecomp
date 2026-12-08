struct Obj { int a; };
extern struct Obj D_003FA928;
asm(".extern D_003FA928, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0010ec78(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FA928);
        } else {
            FUN_0017c738(&D_003FA928, 2);
        }
    }
}
