struct Obj { int a; };
extern struct Obj D_003FAAE8;
asm(".extern D_003FAAE8, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0014d338(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FAAE8);
        } else {
            FUN_0017c738(&D_003FAAE8, 2);
        }
    }
}
