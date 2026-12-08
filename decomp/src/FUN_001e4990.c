struct Obj { int a; };
extern struct Obj D_003FB290;
asm(".extern D_003FB290, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_001e4990(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FB290);
        } else {
            FUN_0017c738(&D_003FB290, 2);
        }
    }
}
