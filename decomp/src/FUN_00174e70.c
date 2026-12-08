struct Obj { int a; };
extern struct Obj D_003FADE0;
asm(".extern D_003FADE0, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_00174e70(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FADE0);
        } else {
            FUN_0017c738(&D_003FADE0, 2);
        }
    }
}
