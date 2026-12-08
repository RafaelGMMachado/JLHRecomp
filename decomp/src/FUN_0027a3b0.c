struct Obj { int a; };
extern struct Obj D_003FBA50;
asm(".extern D_003FBA50, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0027a3b0(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FBA50);
        } else {
            FUN_0017c738(&D_003FBA50, 2);
        }
    }
}
