struct Obj { int a; };
extern struct Obj D_003FA918;
asm(".extern D_003FA918, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_00108a68(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FA918);
        } else {
            FUN_0017c738(&D_003FA918, 2);
        }
    }
}
