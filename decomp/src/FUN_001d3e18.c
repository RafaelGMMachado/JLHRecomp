struct Obj { int a; };
extern struct Obj D_003FB1F8;
asm(".extern D_003FB1F8, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_001d3e18(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FB1F8);
        } else {
            FUN_0017c738(&D_003FB1F8, 2);
        }
    }
}
