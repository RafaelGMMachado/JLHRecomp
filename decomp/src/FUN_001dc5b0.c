struct Obj { int a; };
extern struct Obj D_003FB250;
asm(".extern D_003FB250, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_001dc5b0(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FB250);
        } else {
            FUN_0017c738(&D_003FB250, 2);
        }
    }
}
