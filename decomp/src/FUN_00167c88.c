struct Obj { int a; };
extern struct Obj D_003FAC98;
asm(".extern D_003FAC98, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_00167c88(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FAC98);
        } else {
            FUN_0017c738(&D_003FAC98, 2);
        }
    }
}
