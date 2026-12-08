struct Obj { int a; };
extern struct Obj D_003FB9A0;
asm(".extern D_003FB9A0, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_0026f888(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FB9A0);
        } else {
            FUN_0017c738(&D_003FB9A0, 2);
        }
    }
}
