struct Obj { int a; };
extern struct Obj D_003FAF88;
asm(".extern D_003FAF88, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0018a868(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FAF88);
        } else {
            FUN_0017c738(&D_003FAF88, 2);
        }
    }
}
